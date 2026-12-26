
#pragma once

#include <string>
#include <vector>
#include <map>
#include <cstdint>
#include <cstddef>

// Using-declarations of standard types at global scope (issue #51)
using std::int8_t;
using std::int16_t;
using std::int32_t;
using std::uint64_t;
using std::size_t;

namespace header_syntax {

// Redeclaration of the same typedef via std:: and global name
typedef std::uint16_t Word;
typedef uint16_t Word;

// Raw string literals containing parentheses and quotes
inline const char *rawStrings() {
    return R"(f())" R"x(a)"b)x";
}

// Attribute specifiers in various positions
[[maybe_unused]] typedef int Count;
using IntList [[maybe_unused]] = std::vector<int>;

// Multiple declarators in a single typedef
typedef int Triple[3], *SinglePtr, Single;
typedef int Attributed [[maybe_unused]];

#define HEADER_SYNTAX_ARRAY_LENGTH 4
typedef int MacroArray[HEADER_SYNTAX_ARRAY_LENGTH];

// Compiler-specific types - ignored
#ifdef _MSC_VER
typedef signed __int64 MsSigned;
typedef unsigned __int64 MsUnsigned;
#endif

// Real and false comments in preprocessor directives
#define HEADER_SYNTAX_ANY_TYPE "*/*"
typedef int AfterString;
#define HEADER_SYNTAX_QUOTE '"' // see docs/*
typedef int AfterLineComment;
#define HEADER_SYNTAX_ESCAPES "\\" "\"/*" /* it's
typedef double AfterEscapes; */
typedef int AfterEscapes;
#define HEADER_SYNTAX_SEPARATOR 10'000 /*
typedef double AfterSeparator; */
typedef int AfterSeparator;
#define HEADER_SYNTAX_CONTINUED "/*" \
    typedef double AfterContinued;
typedef int AfterContinued;

struct [[nodiscard]] Plain {
    int p;

    bool operator==(const Plain &) const = default;
};

struct alignas(4) Aligned {
    int q;

    bool operator==(const Aligned &) const = default;
};

// Macros and compiler-specific attributes
#define HEADER_SYNTAX_API
#define HEADER_SYNTAX_QUALIFIER const
#ifndef __GNUC__
#define __attribute__(x)
#endif

struct HEADER_SYNTAX_API Exported {
    int e = 0;

    bool operator==(const Exported &) const = default;
};

struct HEADER_SYNTAX_API ExportedFinal final : Exported {
    int f = 0;

    bool operator==(const ExportedFinal &) const = default;
};

struct __attribute__((aligned(8))) GnuAligned {
    int __attribute__((aligned(8))) g = 0;
    float h[2] __attribute__((aligned(8))) = { };

    bool operator==(const GnuAligned &) const = default;
};

typedef struct GnuTypedefStruct {
    int t = 0;

    bool operator==(const GnuTypedefStruct &) const = default;
} __attribute__((aligned(8))) GnuTypedef;

enum [[nodiscard]] Unscoped {
    U1 [[maybe_unused]] = 1,
    U2 [[maybe_unused]],
    U3 = 3
};

enum class [[nodiscard]] Scoped : int {
    S1,
    S2 [[maybe_unused]]
};

namespace [[deprecated]] legacy {
    struct Old { int o; };
}

// Aliases of enclosing structures
struct Node {
    typedef Node Self;
    struct Child {
        using Parent = Node;
        int c = 0;

        bool operator==(const Child &) const = default;
    } child;
    int n = 0;

    bool operator==(const Node &) const = default;
};

// Data members between pointers and functions
struct Functions {
    int f0 = 0;
    int &ref() { return f0; }
    int f1 = 0;
    int *ptr() { return &f0; }
    int f2 = 0;
    const int *const *constPtr() { return nullptr; }
    int f3 = 0;
    Functions &operator=(const Functions &other) { f0 = other.f0; return *this; }
    int f4 = 0;
    int &operator[](int i) { return i ? f1 : f0; }
    int f5 = 0;
    int *p1 = nullptr, f6 = 0, *const p2 = nullptr, f7 = 0;
    int *(*fn)(int) = nullptr, f8 = 0;
    int *__restrict p3 = nullptr, f9 = 0;
    int *HEADER_SYNTAX_QUALIFIER p4 = nullptr, f10 = 0;

    Functions() = default;
    Functions(const Functions &) = default;
    bool operator==(const Functions &) const = default;
};

struct Main {
    // Attributes and alignment specifiers
    [[no_unique_address]] int x;
    alignas(8) double y;
    int w [[no_unique_address]] = 5;
    // Brace initializers
    int a{5};
    std::vector<int> v{1, 2};
    int b {3}, c{4};
    std::map<std::string, int> m{{"k", 2}};
    // Other types declared above
    Unscoped u = U1;
    Scoped s = Scoped::S1;
    Plain plain;
    Aligned aligned;
    IntList list;
    Count count = 7;
    int8_t i8 = 0;
    int16_t i16 = 0;
    int32_t i32 = 0;
    uint64_t u64 = 0;
    size_t sz = 0;
    Word word = 0;
    Triple triple = { };
    Single single = 0;
    Attributed attributed = 0;
    Node node;
    Functions functions;
    ExportedFinal exportedFinal;
    GnuAligned gnuAligned;
    GnuTypedef gnuTypedef;
    struct Exported elaborated { }; // variable, not structure definition
    int binaryLength[0b11] = { };
    // Unusual names of fundamental types
    signed si = 0;
    int unsigned iu = 0;
    char signed cs = 0;
    short unsigned su = 0;
    long unsigned int lui = 0;
    long int long lil = 0;
    double long dl = 0;
    // Array length is unknown - ignored
    MacroArray macroArray = { };
    AfterString afterString = 0;
    AfterLineComment afterLineComment = 0;
    AfterEscapes afterEscapes = 0;
    AfterSeparator afterSeparator = 0;
    AfterContinued afterContinued = 0;
    // Not data members
    static constexpr int LIMIT = 3;
    [[nodiscard]] int sum() const { return a+b+c; }

    bool operator==(const Main &) const = default;
};

}
