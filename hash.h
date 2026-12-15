/*
 * hash.h
 * Sharon Kuang (skuang01) and Bryan Li (bli20)
 * Date: 12/13/2026
 *
 * CS 15 - Project 4: gerp
 *
 * Purpose:
 * Interface for a two-level "hash in a hash" index of words.
 * HashTable (outer) is keyed by the lowercase form of a word, and each
 * entry stores every line any capitalization of that word appears on
 * (used for case-insensitive queries) plus an InnerHashTable. The
 * InnerHashTable is keyed by the word's exact capitalization and stores
 * the lines that exact spelling appears on (used for case-sensitive
 * queries). Lines are stored as int indices, not text, to save memory.
 * Both tables use separate chaining and resize when the load factor
 * reaches 0.7.
 */

#ifndef HASH_H
#define HASH_H

#include <string>
#include <vector>

using namespace std;

/*
    inner hash table
    key: word's hash function
    value: struct of the word & all the lines it appears on
*/
struct InnerTableValue {
    string exactWord;
    vector<int> lineInfo;
};
class InnerHashTable {
public:
    InnerHashTable();

    void insert(string word, int lineId);
    const vector<int> *find(string word) const;
    int size() const;

private:
    static const int INITIAL_TABLE_SIZE = 25;

    int currentTableSize;
    int entryCount;

    vector<vector<InnerTableValue>> buckets;

    int hashFunction(string word) const;
    void resize();
};

/*
    main hash table for all indexed words.
    key: lowercase & case insenstive's word's hash function
    value: struct of the word & location to that case insentivie's hash table
*/
struct OuterTableValue {
    string lowercaseWord;
    InnerHashTable caseSenTable;
    vector<int> all_lines;
};
class HashTable {
public:
    HashTable();

    void insert(string lowercaseWord, string exactWord, int lineId);
    const OuterTableValue *find(string lowercaseWord) const;

private:
    static const int INITIAL_TABLE_SIZE = 25;

    int currentTableSize;
    int entryCount;

    vector<vector<OuterTableValue>> hashTable;

    int hashFunction(string word) const;
    void resize();
};

#endif