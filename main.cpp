/*
 * main.cpp
 * Sharon Kuang (skuang01) and Bryan Li (bli20)
 * December 2026
 *
 * CS 15 - Project 4: gerp
 *
 * Purpose:
 * Driver for the gerp program. Checks the command-line arguments and,
 * if they are valid, creates a Gerp object and runs it on the given
 * directory and output file.
 *
 * Usage: ./gerp inputDirectory outputFile
 */

#include <iostream>
#include <string>
#include "gerp.h"

using namespace std;

/*
 * name:      main
 * purpose:   check the command-line arguments, then index the given
 *            directory and run the gerp query loop
 * arguments: argc = number of command-line arguments
 *            argv = the arguments: program name, directory to index,
 *                   and name of the first output file
 * returns:   EXIT_FAILURE if the number of arguments is wrong,
 *            otherwise EXIT_SUCCESS
 * effects:   prints a usage message to cerr on bad arguments; otherwise
 *            builds the index, runs queries, and writes results to the
 *            output file
 */
int main(int argc, char *argv[]){
    if (argc != 3){
        cerr << "Usage: ./gerp inputDirectory outputFile" << endl;
        return 1;
    }
    string dir = argv[1];
    string outputFile = argv[2];
    
    Gerp gerp;
    gerp.run(dir, outputFile);

    return EXIT_SUCCESS;
}