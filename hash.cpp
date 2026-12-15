/*
 * hash.cpp
 * Sharon Kuang (skuang01) and Bryan Li (bli20)
 * Date: 12/13/2026

 * CS 15 - Project 4: gerp
 *
 * Purpose:
 * Implements two hash tables using separate chaining.
 * The outer table indexes lowercase words, while the
 * inner table stores exact-case words and their line IDs.
 */

#include <string>
#include <vector>
#include <functional>
#include "hash.h"

using namespace std;

/*
 *  Inner Hash Table
 */

/*
 * name:      InnerHashTable
 * purpose:   Initializes an empty case-sensitive hash table.
 * arguments: None.
 * returns:   None.
 * effects:   Allocates the initial buckets and sets entryCount to 0.
 */
InnerHashTable::InnerHashTable()
{
    currentTableSize = INITIAL_TABLE_SIZE;
    entryCount = 0;

    buckets.resize(currentTableSize);
}
/*
 * name:      insert
 * purpose:   Inserts a word and its associated line ID.
 * arguments: a string for the exact-case word to insert and
 *            an int for the ID of the line containing the word
 * returns:   nothing
 * effects:   Modifies the hash table and may resize it.
 */
void InnerHashTable::insert(string word, int lineId)
{
    int index = hashFunction(word);

    // Check if the exact word already exists
    for (int i = 0; i < (int)buckets[index].size(); i++) {
        if (buckets[index][i].exactWord == word) {

            vector<int> &lines = buckets[index][i].lineInfo;

            // Avoid consecutive duplicate line IDs
            if (lines.empty() or lines.back() != lineId) {
                lines.push_back(lineId);
            }

            return;
        }
    }
    InnerTableValue newEntry;
    newEntry.exactWord = word;
    newEntry.lineInfo.push_back(lineId);

    buckets[index].push_back(newEntry);
    entryCount++;

    // Check whether resizing is needed
    if ((double)entryCount / currentTableSize >= 0.7) {
        resize();
    }
}
/*
 * name:      find
 * purpose:   Searches for an exact-case word.
 * arguments: a string for the word to search for
 * returns:   A pointer to the word's line IDs, or nullptr
 *            if the word does not exist.
 * effects:   None.
 */
const vector<int> *InnerHashTable::find(string word) const
{
    int index = hashFunction(word);

    for (int i = 0; i < (int)buckets[index].size(); i++) {
        if (buckets[index][i].exactWord == word) {
            return &buckets[index][i].lineInfo;
        }
    }

    return nullptr;
}
/*
 * name:      hashFunction
 * purpose:   Calculates the bucket index for an exact-case word.
 * arguments: word - the word to hash.
 * returns:   The bucket index for the word.
 * effects:   None.
 */
int InnerHashTable::hashFunction(string word) const
{
    return hash<string>{}(word) % currentTableSize;
}
/*
 * name:      resize
 * purpose:   Doubles the table capacity when the load factor is
 *            too high and rehashes all existing entries.
 * arguments: None.
 * returns:   Nothing.
 * effects:   Modifies the bucket array and currentTableSize.
 */
void InnerHashTable::resize()
{
    int newSize = currentTableSize * 2;

    vector<vector<InnerTableValue>> newTable(newSize);

    // Rehash every entry into the new table
    for (int i = 0; i < currentTableSize; i++) {
        for (int j = 0; j < (int)buckets[i].size(); j++) {

            InnerTableValue current = buckets[i][j];

            int newIndex =
                hash<string>{}(current.exactWord) % newSize;

            newTable[newIndex].push_back(current);
        }
    }

    buckets = newTable;
    currentTableSize = newSize;
}

/*
 * name:      size
 * purpose:   Gets the number of distinct exact-case words stored.
 * arguments: None.
 * returns:   The number of entries in the inner hash table.
 * effects:   None.
 */
int InnerHashTable::size() const
{
    return entryCount;
}

/*
 * Outer Hash Table
 */

/*
 * name:      HashTable
 * purpose:   Initializes an empty outer hash table.
 * arguments: None.
 * returns:   None.
 * effects:   Allocates the initial buckets and sets entryCount to 0.
 */
HashTable::HashTable()
{
    currentTableSize = INITIAL_TABLE_SIZE;
    entryCount = 0;

    hashTable.resize(currentTableSize);
}
/*
 * name:      insert
 * purpose:   Inserts a lowercase word into the outer table and
 *            stores its exact capitalization and line ID in the
 *            corresponding inner hash table.
 * arguments: lowercaseWord - the lowercase key.
 *            exactWord - the original capitalization of the word.
 *            lineId - the ID of the line containing the word.
 * returns:   Nothing.
 * effects:   Modifies the hash tables and may resize them.
 */
void HashTable::insert(string lowercaseWord, string exactWord, int lineId)
{
    int index = hashFunction(lowercaseWord);

    // Check if the lowercase word already exists
    for (int i = 0; i < (int)hashTable[index].size(); i++) {
        if (hashTable[index][i].lowercaseWord == lowercaseWord) {
            vector<int> &all = hashTable[index][i].all_lines;

            if (all.empty() or all.back() != lineId) {
                all.push_back(lineId);
            }

            hashTable[index][i].caseSenTable.insert(exactWord, lineId);

            return;
        }
    }

    // Create a new outer entry
    OuterTableValue newEntry;
    newEntry.lowercaseWord = lowercaseWord;
    newEntry.all_lines.push_back(lineId);
    newEntry.caseSenTable.insert(exactWord, lineId);

    hashTable[index].push_back(newEntry);
    entryCount++;

    // Check whether resizing is needed
    if ((double)entryCount / currentTableSize >= 0.7) {
        resize();
    }
}
/*
 * name:      find
 * purpose:   Searches for a lowercase word in the outer table.
 * arguments: lowercaseWord - the lowercase key to find.
 * returns:   A pointer to the matching OuterTableValue, or
 *            nullptr if the word does not exist.
 * effects:   None.
 */
const OuterTableValue *HashTable::find(string lowercaseWord) const
{
    int index = hashFunction(lowercaseWord);

    for (int i = 0; i < (int)hashTable[index].size(); i++) {
        if (hashTable[index][i].lowercaseWord == lowercaseWord) {
            return &hashTable[index][i];
        }
    }

    return nullptr;
}
/*
 * name:      hashFunction
 * purpose:   Calculates the bucket index for a lowercase word.
 * arguments: word - the lowercase word to hash.
 * returns:   The bucket index for the word.
 * effects:   None.
 */
int HashTable::hashFunction(string word) const
{
    return hash<string>{}(word) % currentTableSize;
}

void HashTable::resize()
{
    int newSize = currentTableSize * 2;

    vector<vector<OuterTableValue>> newTable(newSize);

    for (int i = 0; i < currentTableSize; i++) {
        for (int j = 0; j < (int)hashTable[i].size(); j++) {
            OuterTableValue current = hashTable[i][j];

            int newIndex = hash<string>{}(current.lowercaseWord) % newSize;

            newTable[newIndex].push_back(current);
        }
    }

    hashTable = newTable;
    currentTableSize = newSize;
}