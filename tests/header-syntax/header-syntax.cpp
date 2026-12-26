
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
    i.triple[0] = 97, i.triple[1] = 101, i.triple[2] = 103;
    i.single = 107;
    i.attributed = 109;
    i.node.child.c = 113;
    i.node.n = 127;
    i.functions.f0 = 131;
    i.functions.f1 = 137;
    i.functions.f2 = 139;
    i.functions.f3 = 149;
    i.functions.f4 = 151;
    i.functions.f5 = 157;
    i.functions.f6 = 163;
    i.functions.f7 = 167;
    i.functions.f8 = 173;
    i.functions.f9 = 239;
    i.functions.f10 = 271;
    i.exportedFinal.e = 241;
    i.exportedFinal.f = 251;
    i.gnuAligned.g = 257;
    i.gnuAligned.h[0] = 277.5f, i.gnuAligned.h[1] = 281.5f;
    i.gnuTypedef.t = 263;
    i.elaborated.e = 269;
    i.binaryLength[0] = 179, i.binaryLength[1] = 181, i.binaryLength[2] = 191;
    i.si = -193;
    i.iu = 4000000000u;
    i.cs = -101;
    i.su = 60000;
    i.lui = 197;
    i.lil = -9000000000000000000ll;
    i.dl = 199.5l;
    i.afterString = 211;
    i.afterLineComment = 223;
    i.afterEscapes = 227;
    i.afterSeparator = 229;
    i.afterContinued = 233;

    std::string json;
    CHECK_RESULT(Serializer::serialize(json, i));
    DUMP_JSON("header-syntax", json);
    CHECK_RESULT(Parser::parse(o, json.c_str()));
    CHECK(o == i);
}
