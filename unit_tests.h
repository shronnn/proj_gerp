#include <cassert>
#include <sstream>
#include <iostream>
#include <string>
#include "processing.h"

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
    assert(output.find("test_dir/a.txt") != npos);
    assert(output.find("test_dir/nested/b.txt") != npos);
}