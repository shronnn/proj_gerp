#ifndef __PROCESSING_H
#define __PROCESSING_H

#include "FSTree.h"
#include "DirNode.h"
/*
 * processing.h
 * CS 15 - Project 4: gerp
 *
 * Purpose:
 * Declares functions for processing strings and traversing directories. 
 *
 * Authors: Bryan Li and Sharon Kuang
 */

#include <string>
using namespace std;

string stripNonAlphaNum(string input);
void traverseDirectory(string directory);
void traverseHelper(DirNode *node, string path);
bool isNumOrChar(char c);

#endif 