#include <cassert>
#include <sstream>
#include <iostream>
#include <string>
#include <vector>
#include "processing.h"
#include "hash.h"

using namespace std;

void strip_none(){
    assert(stripNonAlphaNum("") == "");
}

void strip_spec_char(){
    assert(stripNonAlphaNum("!@#$%^&*()_-=+") == "");
    assert(stripNonAlphaNum("---...   ") == "");
    assert(stripNonAlphaNum("?") == "");
}

void strip_one_char() {
    assert(stripNonAlphaNum("g") == "g");
    assert(stripNonAlphaNum("6") == "6");
}

void strip_edges_and_inside() {
    assert(stripNonAlphaNum("@##!!#!!#COMP-15!!!!!!!") == "COMP-15");
    assert(stripNonAlphaNum("...hello...") == "hello");
    assert(stripNonAlphaNum("comp&!$15") == "comp&!$15");
    assert(stripNonAlphaNum("BoomBam") == "BoomBam");
}

void trav_dir_test() {
    ostringstream oss;
    streambuf *old_cout = cout.rdbuf(oss.rdbuf());

    traverseDirectory("test_dir");

    cout.rdbuf(old_cout);
    string output = oss.str();

    assert(!output.empty());
    assert(output.find("test_dir/a.txt") != string::npos);
    assert(output.find("test_dir/nested/b.txt") != string::npos);
}

//TESTS FOR INNER TABLE

void inner_empty_table(){
    InnerHashTable h;
    assert(h.size() == 0);
    assert(h.find("we") == nullptr);
}

void inner_insert(){
    InnerHashTable h;
    h.insert("Hi", 3);

    const vector<int> *lines = h.find("Hi");
    assert(lines != nullptr);
    assert(lines->size() == 1);
    assert((*lines)[0] == 3);
    assert(h.size() == 1);
}

void inner_case_sense(){
    InnerHashTable h;
    h.insert("Hi", 1);
    h.insert("hi", 2);

    assert(h.size() == 2);
    assert(h.find("Hi") != nullptr);
    assert(h.find("hi") != nullptr);
    assert(h.find("HI") == nullptr);

    assert(h.find("Hi")->size() == 1);
    assert((*h.find("Hi"))[0] == 1);
    assert(h.find("hi")->size() == 1);
    assert((*h.find("hi"))[0] == 2);
}

void inner_no_duplicate_lines(){
    InnerHashTable h;
    h.insert("hi", 5);
    h.insert("hi", 5);
    h.insert("hi", 5);

    const vector<int> *lines = h.find("hi");
    assert(lines->size() == 1);
    assert((*lines)[0] == 5);
    assert(h.size() == 1);
}

void inner_multiple_lines_in_order(){
    InnerHashTable h;
    h.insert("hi", 1);
    h.insert("hi", 4);
    h.insert("hi", 4);
    h.insert("hi", 9);

    const vector<int> *lines = h.find("hi");
    assert(lines->size() == 3);
    assert((*lines)[0] == 1);
    assert((*lines)[1] == 4);
    assert((*lines)[2] == 9);
}

void inner_resize_keep_all(){
    InnerHashTable h;
    const int N = 200;
    for (int i = 0; i < N; i++) {
        h.insert("t" + to_string(i), i);
    }

    assert(h.size() == N);
    for (int i = 0; i < N; i++) {
        const vector<int> *lines = h.find("t" + to_string(i));
        assert(lines != nullptr);
        assert(lines->size() == 1);
        assert((*lines)[0] == i);
    }
    assert(h.find("t" + to_string(N)) == nullptr);
}

// A word's line list keeps growing correctly across a resize.
void inner_lines_survive_resize()
{
    InnerHashTable h;
    h.insert("keep", 0);
    for (int i = 1; i <= 100; i++) {
        h.insert("filler" + to_string(i), i);  // forces resizes
    }
    h.insert("keep", 500);

    const vector<int> *lines = h.find("keep");
    assert(lines != nullptr);
    assert(lines->size() == 2);
    assert((*lines)[0] == 0);
    assert((*lines)[1] == 500);
}

/* ================================================================
 *                       HashTable tests
 * ================================================================ */

// A brand-new outer table has nothing in it.
void outer_empty_table()
{
    HashTable h;
    assert(h.find("we") == nullptr);
}

// Inserting creates an outer entry keyed by the lowercase word.
void outer_insert_one()
{
    HashTable h;
    h.insert("we", "We", 7);

    const OuterTableValue *v = h.find("we");
    assert(v != nullptr);
    assert(v->lowercaseWord == "we");
    assert(v->all_lines.size() == 1);
    assert(v->all_lines[0] == 7);

    const vector<int> *exact = v->caseSenTable.find("We");
    assert(exact != nullptr);
    assert(exact->size() == 1);
    assert((*exact)[0] == 7);
}

// Every capitalization lands in the SAME outer entry, but in DIFFERENT
// inner entries. This is the core "hash in a hash" behavior.
void outer_variants_share_entry()
{
    HashTable h;
    h.insert("we", "We", 0);
    h.insert("we", "we", 1);
    h.insert("we", "WE", 2);

    const OuterTableValue *v = h.find("we");
    assert(v != nullptr);

    // @i answer: all three lines
    assert(v->all_lines.size() == 3);
    assert(v->all_lines[0] == 0);
    assert(v->all_lines[1] == 1);
    assert(v->all_lines[2] == 2);

    // case-sensitive answers: one line each
    assert(v->caseSenTable.size() == 3);
    assert((*v->caseSenTable.find("We"))[0] == 0);
    assert((*v->caseSenTable.find("we"))[0] == 1);
    assert((*v->caseSenTable.find("WE"))[0] == 2);
    assert(v->caseSenTable.find("wE") == nullptr);
}

// Two capitalizations on the same line ("We went, we won") must give
// that line only ONCE in all_lines, but once in EACH inner list.
void outer_all_lines_no_duplicates()
{
    HashTable h;
    h.insert("we", "We", 4);
    h.insert("we", "we", 4);
    h.insert("we", "we", 4);

    const OuterTableValue *v = h.find("we");
    assert(v->all_lines.size() == 1);
    assert(v->all_lines[0] == 4);

    assert(v->caseSenTable.find("We")->size() == 1);
    assert(v->caseSenTable.find("we")->size() == 1);
}

// Different words stay completely separate.
void outer_different_words_separate()
{
    HashTable h;
    h.insert("we", "we", 1);
    h.insert("are", "are", 1);
    h.insert("champions", "Champions", 2);

    assert(h.find("we")->all_lines.size() == 1);
    assert(h.find("are")->all_lines.size() == 1);
    assert(h.find("champions")->all_lines[0] == 2);
    assert(h.find("the") == nullptr);
}

// find() expects a LOWERCASE key. Passing a capitalized key finds
// nothing - this documents that the caller (Gerp) must lowercase.
void outer_find_needs_lowercase_key()
{
    HashTable h;
    h.insert("we", "We", 1);
    assert(h.find("we") != nullptr);
    assert(h.find("We") == nullptr);
}

// Insert enough distinct words to force several outer resizes.
void outer_resize_keeps_everything(){
    HashTable h;
    const int N = 5000;
    for (int i = 0; i < N; i++) {
        string w = "word" + to_string(i);
        h.insert(w, w, i);
    }
    for (int i = 0; i < N; i++) {
        string w = "word" + to_string(i);
        const OuterTableValue *v = h.find(w);
        assert(v != nullptr);
        assert(v->lowercaseWord == w);
        assert(v->all_lines.size() == 1);
        assert(v->all_lines[0] == i);
        assert(v->caseSenTable.find(w) != nullptr);
    }
}

// An entry's inner table and all_lines must survive an outer resize
// intact (resize copies/moves the whole OuterTableValue).
void outer_inner_table_survives_resize()
{
    HashTable h;
    h.insert("we", "We", 0);
    h.insert("we", "we", 1);

    for (int i = 0; i < 3000; i++) {           // forces outer resizes
        string w = "filler" + to_string(i);
        h.insert(w, w, i + 2);
    }
    h.insert("we", "WE", 9000);

    const OuterTableValue *v = h.find("we");
    assert(v != nullptr);
    assert(v->all_lines.size() == 3);
    assert(v->all_lines[2] == 9000);
    assert(v->caseSenTable.size() == 3);
    assert((*v->caseSenTable.find("We"))[0] == 0);
    assert((*v->caseSenTable.find("we"))[0] == 1);
    assert((*v->caseSenTable.find("WE"))[0] == 9000);
}

// Words with symbols in the middle are just normal keys.
void outer_symbols_in_middle(){
    HashTable h;
    h.insert("comp&!$15", "comp&!$15", 3);
    assert(h.find("comp&!$15") != nullptr);
    assert(h.find("comp") == nullptr);
}

//tests for stipping nonalpha char

void strip_spec_examples(){
    assert(stripNonAlphaNum("comp") == "comp");
    assert(stripNonAlphaNum("comp.") == "comp");
    assert(stripNonAlphaNum("Comp") == "Comp");
    assert(stripNonAlphaNum("-comp") == "comp");
    assert(stripNonAlphaNum("&&comp") == "comp");
    assert(stripNonAlphaNum("comp?!") == "comp");
    assert(stripNonAlphaNum("@#comp?@!") == "comp");
    assert(stripNonAlphaNum("@##!!#!@!#COMP-15!!!!!!!") == "COMP-15");
}

//nonalpha char in the middle of alphanumeric char are kept
void strip_keeps_middle(){
    assert(stripNonAlphaNum("comp&!$67") == "comp&!$67");
    assert(stripNonAlphaNum("!!don't!!") == "don't");
}

void strip_all_symbols(){
    assert(stripNonAlphaNum("") == "");
    assert(stripNonAlphaNum("!!!") == "");
    assert(stripNonAlphaNum("---") == "");
}

void strip_short_and_numbers(){
    assert(stripNonAlphaNum("w") == "w");
    assert(stripNonAlphaNum("!w!") == "w");
    assert(stripNonAlphaNum("(6767)") == "6767");
}