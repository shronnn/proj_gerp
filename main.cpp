#include <iostream>
#include <string>
#include <fstream>
#include "gerp.h"

int main(int argc, char *argv[]){
    if (argc != 3){
        cerr << "Usage: ./gerp inputDirectory outputFile" << endl;
        return 1;
    }
    string dir = argv[1];
    string outputFile = argv[2];

    ofstream outStream(ouputFile);
    if (!outStream.is_open()){
        cerr << "Error: could not open output file " << outFile << endl;
        return 1;
    }
    
    Gerp gerp;
    //whatever our gerp funcs r

    return 0;
}