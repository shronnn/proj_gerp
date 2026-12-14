#include "gerp.h"
#include "FSTree.h"
#include "processing.h"
#include <iostream>
#include <cctype>

using namespace std;


void Gerp::run(const string &dir, const string &outfile_name){
    make_index(dir);
    outfile.open(outfile_name);
    cmd_loop();
    outfile.close();
}

void Gerp::make_index(const string &dir){
    FSTree tree(dir);
    index_dir(tree.getRoot(), dir);
}

void Gerp::index_dir(DirNode *node, const string &path){
    if (node == nullptr) {
        return;
    }
    
    for (int i = 0; i < node->numFiles(); i++) {
        index_file(path + "/" + node->getFile(i));
    }

    for (int i = 0; i < node->numSubDirs(); i++) {
        DirNode *next = node->getSubDir(i);
        std::string nextPath = path + "/" + next->getName();
        index_dir(next, nextPath);
    }
}

void Gerp::index_file(const string &path){
    int file_index = file_paths.size();
    file_paths.push_back(path);

    ifstream in(path);
    if (!in){
        return;
    }

    string line;
    int line_num = 0;
    while (getline(in, line)){
        line_num++;
        int line_index = all_lines.size();
        all_lines.push_back({file_index, line_num, line});
        index_line(line, line_index);
    }

}

void Gerp::index_line(const string &line, int line_index){
    string part;

    for (int i = 0; i < (int)line.length(); i++){
        if (isspace(line[i])){
            handle_part(part, line_index);
            part = "";
        }
        else{
            part += line[i];
        }
    }
    handle_part(part, line_index);
}

void Gerp::handle_part(const string &part, int line_index){
    string word = stripNonAlphaNum(part);
    if (!word.empty()){
        index.insert(toLower(word), word, line_index);
    }
}

void Gerp::cmd_loop(){
    string cmd;

    cout << "Query? ";

    while (cin >> cmd){
        if (cmd == "@q" or cmd == "@quit"){
            break;
        }
        else if (cmd == "@i" or cmd == "@insensitive"){
            string word;
            if (cin >> word){
                search(word, true);
            }
        }
        else if (cmd == "@f"){
            string new_name;
            if (cin >> new_name){
                outfile.close();
                outfile.open(new_name);
            }
        }
        else {
            search(cmd, false);
        }
        cout << "Query? ";
    }
    cout << "Goodbye! Thank you and have a nice day." << endl;
}

void Gerp::search(const string &query, bool insensitive){
    string word = stripNonAlphaNum(query);
    const OuterTableValue *outer = index.find(toLower(word));

    if (insensitive == true){
        if (outer != nullptr){
            print_results(outer->all_lines);
        }
        else{
            outfile << word << " Not Found." << endl;
        }
    }
    else {
        const vector<int> *lines = nullptr;
        if (outer != nullptr){
            lines = outer->caseSenTable.find(word);
        }

        if (lines != nullptr){
            print_results(*lines);
        }
        else {
            outfile << word << " Not Found. Try with @insensitive or @i." << endl;
        }
    }
}

void Gerp::print_results(const vector<int> &lines){
    for (int i = 0; i < (int)lines.size(); i++){
        const LineInfo &info = all_lines[lines[i]];
        outfile << file_paths[info.file_index] << ":" << info.line_num;
        outfile << ": " << info.text << endl;
    }
}

string Gerp::toLower(const string &s){
    string result = s;
    for (size_t i = 0; i < result.length(); i++){
        result[i] = tolower(result[i]);
    }
    return result;
}
