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

void inner_lines_survive_resize(){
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

//hash table tests

void empty_outer_table(){
    HashTable h;
    assert(h.find("bello") == nullptr);
}

void outer_insert_one(){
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

void outer_variants_share_same_entry(){
    HashTable h;
    h.insert("we", "We", 0);
    h.insert("we", "we", 1);
    h.insert("we", "WE", 2);

    const OuterTableValue *val = h.find("we");
    assert(val != nullptr);

    assert(val->all_lines.size() == 3);
    assert(val->all_lines[0] == 0);
    assert(val->all_lines[1] == 1);
    assert(val->all_lines[2] == 2);

    assert(val->caseSenTable.size() == 3);
    assert((*val->caseSenTable.find("We"))[0] == 0);
    assert((*val->caseSenTable.find("we"))[0] == 1);
    assert((*val->caseSenTable.find("WE"))[0] == 2);
    assert(val->caseSenTable.find("wE") == nullptr);
}

void outer_all_lines_no_duplicates(){
    HashTable h;
    h.insert("we", "We", 4);
    h.insert("we", "we", 4);
    h.insert("we", "we", 4);

    const OuterTableValue *val = h.find("we");
    assert(val->all_lines.size() == 1);
    assert(val->all_lines[0] == 4);

    assert(val->caseSenTable.find("We")->size() == 1);
    assert(val->caseSenTable.find("we")->size() == 1);
}

void outer_different_words_separate(){
    HashTable h;
    h.insert("this", "this", 1);
    h.insert("is", "is", 1);
    h.insert("cs15", "Cs15", 2);

    assert(h.find("this")->all_lines.size() == 1);
    assert(h.find("is")->all_lines.size() == 1);
    assert(h.find("cs15")->all_lines[0] == 2);
    assert(h.find("hi") == nullptr);
}

void outer_find_needs_lowercase_key(){
    HashTable h;
    h.insert("hi", "Hi", 1);
    assert(h.find("hi") != nullptr);
    assert(h.find("Hi") == nullptr);
}

void outer_resize_keeps_everything(){
    HashTable h;
    const int N = 5000;
    for (int i = 0; i < N; i++) {
        string w = "word" + to_string(i);
        h.insert(w, w, i);
    }
    for (int i = 0; i < N; i++) {
        string w = "word" + to_string(i);
        const OuterTableValue *val = h.find(w);
        assert(val != nullptr);
        assert(val->lowercaseWord == w);
        assert(val->all_lines.size() == 1);
        assert(val->all_lines[0] == i);
        assert(val->caseSenTable.find(w) != nullptr);
    }
}

void outer_inner_table_survives_resize(){
    HashTable h;
    h.insert("hi", "Hi", 0);
    h.insert("hi", "hi", 1);

    for (int i = 0; i < 3000; i++) {
        string w = "filler" + to_string(i);
        h.insert(w, w, i + 2);
    }
    h.insert("hi", "HI", 9000);

    const OuterTableValue *val = h.find("hi");
    assert(val != nullptr);
    assert(val->all_lines.size() == 3);
    assert(val->all_lines[2] == 9000);
    assert(val->caseSenTable.size() == 3);
    assert((*val->caseSenTable.find("Hi"))[0] == 0);
    assert((*val->caseSenTable.find("hi"))[0] == 1);
    assert((*val->caseSenTable.find("HI"))[0] == 9000);
}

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