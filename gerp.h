#ifndef __GERP_H
#define __GERP_H

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "FSTree.h"
#include "DirNode.h"

class Gerp {
    public:
        void run(const string &dir, const string &outfile);
    private:
        struct LineInfo{
            string info; //the entire line in the file
            int file_index; //int of which file the line is from
            int line_num; //which line
        };
        vector<string> file_paths; //list of the path for every file
        vector<LineInfo> all_lines; //every line in the directory is in here
        Hash index; //connects all the words to the list of lines
        ofstream outfile; //the file that the results are put into

        void make_index(const string &dir);
        void index_dir(DirNode *node, const string &path);
        void index_file(const string &path);
        void index_line(const string &line, int line_index);
        void handle_part(const string &part, int line_index);
        void cmd_loop();
        void search(const string &search, bool insensitive);
        void print_results(const vector<int> &lines);
};

#endif