
#include "../common.h"
#include "structures.h"
#include <recursion-limit/Parser.h>
#include <recursion-limit/Serializer.h>
#include <string>

using namespace recursion_limit;

static const int RECURSION_DEPTH_LIMIT = 16; // must match config.json

static std::string nestedTree(int depth) {
    std::string json;
    for (int i = 1; i < depth; ++i)
        json += "{\"children\":[";
    json += "{\"children\":[]}";
    for (int i = 1; i < depth; ++i)
        json += "]}";
    return json;
}

static std::string nestedList(int depth) {
    std::string json;
    for (int i = 1; i < depth; ++i)
        json += "{\"value\":1,\"next\":";
    json += "{\"value\":1,\"next\":null}";
    for (int i = 1; i < depth; ++i)
        json += "}";
    return json;
}

void test_recursion_limit() {
    TreeNode tree;
    ListNode list;

    // Nesting up to the limit is accepted, deeper nesting is rejected instead of overflowing the stack
    CHECK_RESULT(Parser::parse(tree, nestedTree(RECURSION_DEPTH_LIMIT).c_str()));
    CHECK(Parser::parse(tree, nestedTree(RECURSION_DEPTH_LIMIT+1).c_str()).type == Parser::Error::RECURSION_DEPTH_EXCEEDED);
    CHECK(Parser::parse(tree, nestedTree(100000).c_str()).type == Parser::Error::RECURSION_DEPTH_EXCEEDED);
    CHECK_RESULT(Parser::parse(list, nestedList(RECURSION_DEPTH_LIMIT).c_str()));
    CHECK(Parser::parse(list, nestedList(RECURSION_DEPTH_LIMIT+1).c_str()).type == Parser::Error::RECURSION_DEPTH_EXCEEDED);
    CHECK(Parser::parse(list, nestedList(100000).c_str()).type == Parser::Error::RECURSION_DEPTH_EXCEEDED);

    // Siblings do not add up
    std::string wide = "{\"children\":[";
    for (int i = 0; i < 1000; ++i)
        wide += i ? ",{\"children\":[]}" : "{\"children\":[]}";
    wide += "]}";
    CHECK_RESULT(Parser::parse(tree, wide.c_str()));
    CHECK(tree.children.size() == 1000);

    // Round trip
    TreeNode i, o;
    i.children.resize(2);
    i.children[1].children.resize(3);
    i.children[1].children[2].children.resize(1);
    std::string json;
    CHECK_RESULT(Serializer::serialize(json, i));
    DUMP_JSON("recursion-limit", json);
    CHECK_RESULT(Parser::parse(o, json.c_str()));
    CHECK(o == i);
}
