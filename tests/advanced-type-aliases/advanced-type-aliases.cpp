
#include "../common.h"
#include "structures.h"
#include <advanced-type-aliases/Parser.h>
#include <advanced-type-aliases/Serializer.h>

using namespace advanced_type_aliases;

void test_advanced_type_aliases() {
    MainStruct i = { }, o = { };
    i.str = "string";
    i.intVector = { 1, 2, 3 };
    i.list = { "a", "b" };
    i.text = "text";
    i.dict = { { "d", { 4, 5 } } };
    i.matrix[0][1] = 1.5f;
    i.matrix[1][0] = -2.5f;
    i.b = 200;
    i.r = 0.25;
    i.points = { { 6, 7 }, { 8, 9 } };
    i.map = { { "m", { 10 } } };
    i.optionalIntVector = IntVector { 11, 12 };
    i.intVectors[1] = { 13 };

    std::string json;
    CHECK_RESULT(Serializer::serialize(json, i));
    DUMP_JSON("advanced-type-aliases", json);
    CHECK_RESULT(Parser::parse(o, json.c_str()));
    CHECK(o == i);

    // Aliases as root types
    IntVector intVector;
    CHECK_RESULT(Parser::parse(intVector, "[ 1, 2, 3 ]"));
    CHECK((intVector == IntVector { 1, 2, 3 }));
    Matrix matrix = { };
    CHECK_RESULT(Parser::parse(matrix, "[ [ 1, 2 ], [ 3, 4 ] ]"));
    CHECK(matrix[1][0] == 3.f);
    Dict dict;
    CHECK_RESULT(Parser::parse(dict, "{ \"k\": [ 5 ] }"));
    CHECK(dict.size() == 1 && dict["k"] == IntVector { 5 });
}
