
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

struct [[nodiscard]] Plain {
    int p;

    bool operator==(const Plain &) const = default;
};

struct alignas(4) Aligned {
    int q;

    bool operator==(const Aligned &) const = default;
};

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
    // Not data members
    static constexpr int LIMIT = 3;
    [[nodiscard]] int sum() const { return a+b+c; }

    bool operator==(const Main &) const = default;
};

}
