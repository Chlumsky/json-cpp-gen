
#pragma once

#include <string>
#include <vector>
#include <optional>
#include <memory>
#include <array>

// Global type names which coincide with identifiers used in generated parsers and serializers

struct buffer { int x; bool operator==(const buffer &) const = default; };
struct json { int y; bool operator==(const json &) const = default; };
struct cur { int z; bool operator==(const cur &) const = default; };
struct value { int v; bool operator==(const value &) const = default; };
struct prev { int p; bool operator==(const prev &) const = default; };
struct key { int k; bool operator==(const key &) const = default; };
struct elem { int e; bool operator==(const elem &) const = default; };
struct i { int n; bool operator==(const i &) const = default; };
struct parse { int q; bool operator==(const parse &) const = default; };
struct recursionBudget { int r; bool operator==(const recursionBudget &) const = default; };

// Coincide with names of generated functions parseFoo / serializeFoo
struct Foo { int a; bool operator==(const Foo &) const = default; };
struct parseFoo { int b; bool operator==(const parseFoo &) const = default; };
struct serializeFoo { int c; bool operator==(const serializeFoo &) const = default; };

// Similar names which do not collide
struct parser { int d; bool operator==(const parser &) const = default; };
struct serialized { int g; bool operator==(const serialized &) const = default; };

struct Configuration {
    std::string name;
    std::vector<Configuration> children;

    bool operator==(const Configuration &) const = default;
};

enum Names { end, error, str, separatorCheck, parseRoot, parsed };

namespace ns {
    struct end { int w; bool operator==(const end &) const = default; };
    enum class Kind { value, cur, buffer, recursionBudget };
}

struct Root {
    buffer b;
    json j;
    cur c;
    value v;
    parse p;
    recursionBudget rb;
    std::vector<prev> prevs;
    std::optional<key> optionalKey;
    std::unique_ptr<elem> elemPtr;
    std::array<i, 2> is;
    Foo foo;
    parseFoo pf;
    serializeFoo sf;
    parser pr;
    serialized sd;
    Configuration configuration;
    Names name;
    std::vector<Names> names;
    ns::end nsEnd;
    ns::Kind kind;
};
