/*
 * gerp.cpp
 * Sharon Kuang (skuang01) and Bryan Li (bli20)
 * Date: 12/13/2026
 *
 * CS 15 - Project 4: gerp
 *
 * Purpose: Implementation of Gerp class. Builds index with FSTree to go 
 * through directory recursively, reads files line by line, splits each line
 * into words based on whitespace, gets rid of starting and ending 
 * non-alphanumeric characters, and puts each word into HashTable. Query loop 
 * reads commands from cin, prompts "Query? ", and writes every result line or 
 * not-found message
 */

#include "gerp.h"
#include "FSTree.h"
#include "processing.h"
#include <iostream>
#include <cctype>

using namespace std;

/*
 * name:      run
 * purpose:   builds index for dir, opens first output file, runs query loop
 * arguments: dir = directory to index; outfile_name = name of first output file
 * returns:   none
 * effects:   fills file_paths, all_lines vector, and index; puts results
 *            into outfile; prints prompts to cout
 */
void Gerp::run(const string &dir, const string &outfile_name){
    make_index(dir);
    outfile.open(outfile_name);
    cmd_loop();
    outfile.close();
}

/*
 * name:      make_index
 * purpose:   create file tree for dir and index every file in it
 * arguments: dir = root directory name
 * returns:   none
 * effects:   fills file_paths, all_lines vector, and index
 */
void Gerp::make_index(const string &dir){
    FSTree tree(dir);
    index_dir(tree.getRoot(), dir);
}

/*
 * name:      index_dir
 * purpose:   index every file in directory, then recurse into each
 *            subdirectory
 * arguments: node = the directory currently being visited; path = the full path
 *            to this directory at that moment
 * returns:   none
 * effects:   indexes every reachable file from the given node
 */
void Gerp::index_dir(DirNode *node, const string &path){
    if (node == nullptr) {
        return;
    }
    
    for (int i = 0; i < node->numFiles(); i++) {
        index_file(path + "/" + node->getFile(i));
    }

    for (int i = 0; i < node->numSubDirs(); i++) {
        DirNode *next = node->getSubDir(i);
        std::string next_path = path + "/" + next->getName();
        index_dir(next, next_path);
    }
}

/*
 * name:      index_file
 * purpose:   read a file line by line, store each line once, and index the
 *            words on each line
 * arguments: path = file's full path
 * returns:   none
 * effects:   adds one entry to file_paths, one entry to all_lines vector per
 *            line, inserts every word into index
 */
void Gerp::index_file(const string &path){
    int file_index = file_paths.size();
    file_paths.push_back(path);

    ifstream in(path);
    if (not in){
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

/*
 * name:      indexLine
 * purpose:   split a line into parts seperated by whitespace and index
 *            each part
 * arguments: line = the line's original text
 *            line_index = line's position in all_lines vector
 * returns:   none
 * effects:   inserts every real word on this line into index
 */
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

/*
 * name:      handle_part
 * purpose:   strip one part and insert it into the index if it = real word
 * arguments: part = raw text between spaces
 *            line_index = the line the part came from
 * returns:   none
 * effects:   might insert a word into index
 */
void Gerp::handle_part(const string &part, int line_index){
    string word = stripNonAlphaNum(part);
    if (not word.empty()){
        index.insert(to_lower(word), word, line_index);
    }
}

/*
 * name:      cmd_loop
 * purpose:   keep prompting for commands and run commands until user types @q, 
 *            @quit, or end of input
 * arguments: none
 * returns:   none
 * effects:   prints prompts and goodbye; runs searches
 */
void Gerp::cmd_loop()
{
    string cmd;
    cout << "Query? ";

    while (cin >> cmd) {
        if (cmd == "@q" or cmd == "@quit") {
            break;
        }
        else if (cmd == "@i" or cmd == "@insensitive") {
            string word;

            if (not(cin >> word)) {
                break;
            }
            search(word, true);
        }
        else if (cmd == "@f") {
            string new_name;

            if (not(cin >> new_name)) {
                break;
            }
            outfile.close();
            outfile.open(new_name);
        }
        else {
            search(cmd, false);
        }
        cout << "Query? ";
    }
    cout << "Goodbye! Thank you and have a nice day." << endl;
}

/*
 * name:      search
 * purpose:   look up one query word and print the results or a
 *            not-found message
 * arguments: query = the raw word the user typed
 *            insens = true for @i / @insensitive, false otherwise
 * returns:   none
 * effects:   writes to outfile
 */
void Gerp::search(const string &query, bool insens){
    string word = stripNonAlphaNum(query);
    const OuterTableValue *outer = index.find(to_lower(word));

    if (insens){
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
            outfile << word << " Not Found. Try with @insensitive or @i.";
            outfile << endl;
        }
    }
}

/*
 * name:      print_results
 * purpose:   print every line in the list in specified format
 * arguments: lines = indices into the all_lines vector
 * returns:   none
 * effects:   writes one line per index to outfile
 */
void Gerp::print_results(const vector<int> &lines){
    for (int i = 0; i < (int)lines.size(); i++){
        const LineInfo &info = all_lines[lines[i]];
        outfile << file_paths[info.file_index] << ":" << info.line_num;
        outfile << ": " << info.text << endl;
    }
}

/*
 * name:      to_lower
 * purpose:   Makes lowercase copy of a word to be used as key for the outer
 *            (case-insensitive) hash table.
 * arguments: s = the word to convert and has original capitalization
 * returns:   A new string with every letter in s changed to lowercase.
 *            nonalpanumeric characters are unchanged.
 * effects:   none
 */
string Gerp::to_lower(const string &s){
    string final_string = s;
    for (size_t i = 0; i < final_string.length(); i++){
        final_string[i] = tolower(final_string[i]);
    }
    return final_string;
}