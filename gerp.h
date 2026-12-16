/*
 * gerp.h
 * Sharon Kuang (skuang01) and Bryan Li (bli20)
 * Date: 12/13/2026
 *
 * CS 15 - Project 4: gerp
 *
 * Purpose: Interface for the Gerp class. Indexes every file in a directory 
 * tree and answers word queries. Stores each file path and each line of text 
 * once, and uses HashTable to map words to the lines they're on. 
 */

#ifndef GERP_H
#define GERP_H

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "FSTree.h"
#include "DirNode.h"
#include "hash.h"

class Gerp {
    public:
        void run(const std::string &dir, const std::string &outName);
    private:
        struct LineInfo{
            int file_index; //int of which file the line is from
            int line_num; //which line
            std::string text; //the entire line in the file
        };
        std::vector<string> file_paths; //list of the path for every file
        //every line in the directory is in here
        std::vector<LineInfo> all_lines;
        HashTable index; //connects all the words to the list of lines
        std::ofstream outfile; //the file that the results are put into

        void make_index(const std::string &dir);
        void index_dir(DirNode *node, const std::string &path);
        void index_file(const std::string &path);
        void index_line(const std::string &line, int line_index);
        void handle_part(const std::string &part, int line_index);
        void cmd_loop();
        void search(const std::string &query, bool insens);
        void print_results(const std::vector<int> &lines);
        string to_lower(const std::string &s);
};

#endif