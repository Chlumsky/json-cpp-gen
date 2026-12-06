
#include "../common.h"
#include "structures.h"
#include <header-syntax/Parser.h>
#include <header-syntax/Serializer.h>

using namespace header_syntax;

void test_header_syntax() {
    // All values differ from defaults so that any member skipped by the header parser fails the comparison
    Main i, o;
    i.x = 11;
    i.y = 2.5;
    i.w = 13;
    i.a = 17;
    i.v = { 19, 23, 29 };
    i.b = 31;
    i.c = 37;
    i.m = { { "x", 41 }, { "y", 43 } };
    i.u = U3;
    i.s = Scoped::S2;
    i.plain.p = 47;
    i.aligned.q = 53;
    i.list = { 59 };
    i.count = 61;
    i.i8 = -67;
    i.i16 = -71;
    i.i32 = -73;
    i.u64 = 79;
    i.sz = 83;
    i.word = 89;

    std::string json;
    CHECK_RESULT(Serializer::serialize(json, i));
    DUMP_JSON("header-syntax", json);
    CHECK_RESULT(Parser::parse(o, json.c_str()));
    CHECK(o == i);
}
