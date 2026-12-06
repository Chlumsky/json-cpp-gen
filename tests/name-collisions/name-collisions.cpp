
#include "../common.h"
#include "structures.h"
#include <name-collisions/Parser.h>
#include <name-collisions/Serializer.h>

// Root has no equality operator because of its std::unique_ptr member
static bool equal(const Root &a, const Root &b) {
    return (
        a.b == b.b && a.j == b.j && a.c == b.c && a.v == b.v && a.p == b.p && a.rb == b.rb &&
        a.prevs == b.prevs && a.optionalKey == b.optionalKey &&
        !a.elemPtr == !b.elemPtr && (!a.elemPtr || *a.elemPtr == *b.elemPtr) &&
        a.is == b.is && a.foo == b.foo && a.pf == b.pf && a.sf == b.sf && a.pr == b.pr && a.sd == b.sd &&
        a.configuration == b.configuration && a.name == b.name && a.names == b.names &&
        a.nsEnd == b.nsEnd && a.kind == b.kind
    );
}

void test_name_collisions() {
    Root in = { }, out = { };
    in.b.x = 1;
    in.j.y = 2;
    in.c.z = 3;
    in.v.v = 4;
    in.p.q = 5;
    in.rb.r = 6;
    in.prevs.resize(2);
    in.prevs[1].p = 7;
    in.optionalKey = key { 8 };
    in.elemPtr.reset(new elem { 9 });
    in.is[1].n = 10;
    in.foo.a = 11;
    in.pf.b = 12;
    in.sf.c = 13;
    in.pr.d = 14;
    in.sd.g = 15;
    in.configuration.name = "top";
    in.configuration.children.resize(1);
    in.configuration.children[0].name = "child";
    in.name = separatorCheck;
    in.names = { end, error, str, parseRoot, parsed };
    in.nsEnd.w = 16;
    in.kind = ns::Kind::recursionBudget;

    std::string text;
    CHECK_RESULT(name_collisions::Serializer::serialize(text, in));
    DUMP_JSON("name-collisions", text);
    CHECK_RESULT(name_collisions::Parser::parse(out, text.c_str()));
    CHECK(equal(out, in));

    // Type whose name coincides with the generated parse function of another type as root type
    parseFoo pfIn = { 17 }, pfOut = { };
    CHECK_RESULT(name_collisions::Serializer::serialize(text, pfIn));
    CHECK_RESULT(name_collisions::Parser::parse(pfOut, text.c_str()));
    CHECK(pfOut == pfIn);
}
