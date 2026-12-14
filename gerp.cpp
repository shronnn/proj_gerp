#include "Gerp.h"
#include "FSTree.h"
#include "processing.h"
#include <iostream>
#include <cctype>

using namespace std;


void Gerp::run(const string &dir, const string &outfile){
    make_index(dir);
    outfile.open();
    cmd_loop();
    outfile.close();
}

void make_index(const string &dir){
    FSTree tree(dir);
    index_dir(tree.getRoot(), dir);
}

void index_dir(DirNode *node, const string &path){
    if (node == nullptr) {
        return;
    }
    
    for (int i = 0; i < node->numFiles() - 1; i++) {
        std::cout << path + "/" + node->getFile(i) << std::endl;
    }

    for (int i = 0; i < node->numSubDirs() - 1; i++) {
        DirNode *next = node->getSubDir(i);
        std::string nextPath = path + "/" + next->getName();
        index_dir(next, nextPath);
    }
}

void index_file(const string &path){
    int file_index = file_paths.size();
    file_paths.push_back(path);

}
void index_line(const string &line, int line_index){
    string part;

    for (int i = 0; i < line.length() - 1; i++){
        if (){
            handle_part(part, line_index);
            part = "";
        }
        else{
            //finish
        }
    }
}

void handle_part(const string &part, int line_index){
    string word = stripNonAlphaNum(part);
    if (!word.isEmpty()){
        index.insert(word, line_index);
    }
}

void cmd_loop(){
    string cmd;

    cout << "Query? ";

    while (cin >> cmd){
        if (cmd == "@q" or cmd == "@quit"){
            break;
        }
        else if (cmd == "@i" or cmd == "@insensitive"){
            string word;
            cin >> word;
            search(word, true);
        }
        else if (cmd == "@f"){
            string 
            //finish
        }
        else {
            search(cmd, false);
        }
        cout << "Query? ";
    }
}

void search(const string &query, bool insensitive){
    string word = query.stripNonAlphaNum();
    //finish
    vector<int> result;
    bool found;


}
void print_results(const vector<int> &lines){
    for (int i = 0; i < (int)lines.size(); i++){
        //finish
    }
}
