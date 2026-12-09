/*
 * processing.cpp
 * CS 15 - Project 4: gerp
 *
 * Purpose: Implements functions for processing strings and recursively
 *      traversing directories. 
 *
 * Authors: Bryan Li and Sharon Kuang
 */

#include <iostream>
#include <cctype>
#include <string>

#include "processing.h"
#include "FSTree.h"
#include "DirNode.h"

/*
 * name:       traverseDirectory
 * purpose:    Recursively traverses a directory and prints the
 *             full path of every file in the directory and its
 *             subdirectories.
 * parameters: a node pointing to the current directory node,
 *             a string leading to the current directory
 * returns:    nothing
 * effects:    prints file paths to standard output
 */
void traverseDirectory(string directory)
{
    FSTree tree(directory);
    DirNode *node = tree.getRoot();
    
    traverseHelper(node, directory);
}
/*
 * name:       traverseHelper
 * purpose:    Recursively traverses a directory and prints the
 *             full path of every file in the directory and its
 *             subdirectories.
 * parameters: a node pointing to the current directory node,
 *             a string leading to the current directory    
 * returns:    nothing 
 * effects:    prints file paths to standard output and recursively
 *             calls itself for each subdirectory
 */
void traverseHelper(DirNode *node, string path)
{
    // Visit every file in the current directory
    if (node == nullptr) {
        return;
    }
    for (int i = 0; i < node->numSubDirs(); i++) {
        DirNode *next = node->getSubDir(i);
        std::string nextPath = path + "/" + next->getName();
        traverseHelper(next, nextPath);
    }
    for (int i = 0; i < node->numFiles(); i++) {
        std::cout << path + "/" + node->getFile(i) << std::endl;
    }
}

/*
 * name:       stripNonAlphaNum
 * purpose:    Removes all leading and trailing non-alphanumeric
 *             characters from a string.
 * parameters: a string to process
 * returns:    the string with leading and trailing non-alphanumeric
 *             characters removed
 * effects:    none
 */
string stripNonAlphaNum(string input)
{
    while(not input.empty() and not isNumOrChar(input[0]))
    {
        input.erase(0,1);
    }
    while (not input.empty() and not isNumOrChar(input[input.length() - 1])) {
        input.pop_back();
    }
    return input;
}
/*
 * name:       isNumOrChar
 * purpose:    checks if a character is a letter or number using ASCII values
 * parameters: a char to check
 * returns:    true if the character is a letter or number, false otherwise
 * effects:    none
 */
bool isNumOrChar(char c)
{
    return (c >= 48 and c <= 57) or (c >= 65 and c <= 90)
            or (c >= 97 and c <= 122);
}