#include <string>
#include <vector>
#include <functional>
#include "hash.h"

using namespace std;

/*
 *  Inner Hash Table
 */

InnerHashTable::InnerHashTable()
{
    currentTableSize = INITIAL_TABLE_SIZE;
    entryCount = 0;

    buckets.resize(currentTableSize);
}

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

    // Create a new entry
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

int InnerHashTable::hashFunction(string word) const
{
    return hash<string>{}(word) % currentTableSize;
}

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

int InnerHashTable::size() const
{
    return entryCount;
}

/*
 * Outer Hash Table
 */
HashTable::HashTable()
{
    currentTableSize = INITIAL_TABLE_SIZE;
    entryCount = 0;

    hashTable.resize(currentTableSize);
}

void HashTable::insert(string lowercaseWord, string exactWord, int lineId)
{
    int index = hashFunction(lowercaseWord);

    // Check if the lowercase word already exists
    for (int i = 0; i < (int)hashTable[index].size(); i++) {
        if (hashTable[index][i].lowercaseWord == lowercaseWord) {

            hashTable[index][i].caseSenTable.insert(exactWord, lineId);

            return;
        }
    }

    // Create a new outer entry
    OuterTableValue newEntry;
    newEntry.lowercaseWord = lowercaseWord;
    newEntry.caseSenTable.insert(exactWord, lineId);

    hashTable[index].push_back(newEntry);
    entryCount++;

    // Check whether resizing is needed
    if ((double)entryCount / currentTableSize >= 0.7) {
        resize();
    }
}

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