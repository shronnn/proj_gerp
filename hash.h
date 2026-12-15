#ifndef __HASH_H
#define __HASH_H

class Hash {
    public:
        Hash();
        //putting data into the table; will get called for every word
        void insert(const string &word, int line_index);

        bool findSensitive();

        bool findInsensitive();

    private:
        struct Variant {
            //exact spelling
            string word;
            //the line where this spelling is; vector for multiple occurances
            vector<int> lines;
        };
        
        struct WordInfo {
            //the lowercase version of word to check for correct word
            string lowerVer; 
            //all lines where the word is seen
            vector<int> allLines;
            //exact spellings (case sensitive)
            vector<Variant> variations;
            //each bucket holds the index #s to the variant vector
            vector<vector<int>> varBuckets;
        };

        void expandOuterHash();
        
}