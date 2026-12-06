
#pragma once

#include <cstddef>
#include <cstdint>

namespace integer_limits {

struct Integers {
    signed char sc;
    short s;
    int i;
    long l;
    long long ll;
    unsigned char uc;
    unsigned short us;
    unsigned u;
    unsigned long ul;
    unsigned long long ull;
    std::int8_t i8;
    std::int16_t i16;
    std::int32_t i32;
    std::int64_t i64;
    std::intptr_t ip;
    std::ptrdiff_t pd;

    bool operator==(const Integers &) const = default;
};

}
