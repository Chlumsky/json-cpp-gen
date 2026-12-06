
#include "../common.h"
#include "structures.h"
#include <integer-limits/Parser.h>
#include <integer-limits/Serializer.h>
#include <limits>
#include <string>

using namespace integer_limits;

// Adds one to a non-negative decimal number
static std::string incremented(std::string digits) {
    int pos = (int) digits.size()-1;
    for (; pos >= 0 && digits[pos] == '9'; --pos)
        digits[pos] = '0';
    if (pos >= 0)
        ++digits[pos];
    else
        digits.insert(digits.begin(), '1');
    return digits;
}

// Checks that the limits of the member's type are parsed and anything beyond is rejected
template <typename T>
static void testLimits(const char *name, T Integers::*member) {
    std::string prefix = std::string("{\"")+name+"\":";
    std::string maxString = std::to_string(+std::numeric_limits<T>::max());
    Integers o = { };
    Parser::Error error = Parser::parse(o, (prefix+maxString+"}").c_str());
    CHECK(error.type == Parser::Error::OK && o.*member == std::numeric_limits<T>::max());
    error = Parser::parse(o, (prefix+incremented(maxString)+"}").c_str());
    CHECK(error.type == Parser::Error::VALUE_OUT_OF_RANGE);
    if (std::numeric_limits<T>::is_signed) {
        std::string minString = std::to_string(+std::numeric_limits<T>::min());
        error = Parser::parse(o, (prefix+minString+"}").c_str());
        CHECK(error.type == Parser::Error::OK && o.*member == std::numeric_limits<T>::min());
        error = Parser::parse(o, (prefix+"-"+incremented(minString.substr(1))+"}").c_str());
        CHECK(error.type == Parser::Error::VALUE_OUT_OF_RANGE);
    } else {
        error = Parser::parse(o, (prefix+"-1}").c_str());
        CHECK(error.type == Parser::Error::TYPE_MISMATCH);
    }
}

template <typename T>
static T limit(bool max) {
    return max ? std::numeric_limits<T>::max() : std::numeric_limits<T>::min();
}

static Integers limits(bool max) {
    Integers x;
    x.sc = limit<signed char>(max);
    x.s = limit<short>(max);
    x.i = limit<int>(max);
    x.l = limit<long>(max);
    x.ll = limit<long long>(max);
    x.uc = limit<unsigned char>(max);
    x.us = limit<unsigned short>(max);
    x.u = limit<unsigned>(max);
    x.ul = limit<unsigned long>(max);
    x.ull = limit<unsigned long long>(max);
    x.i8 = limit<std::int8_t>(max);
    x.i16 = limit<std::int16_t>(max);
    x.i32 = limit<std::int32_t>(max);
    x.i64 = limit<std::int64_t>(max);
    x.ip = limit<std::intptr_t>(max);
    x.pd = limit<std::ptrdiff_t>(max);
    return x;
}

void test_integer_limits() {
    testLimits("sc", &Integers::sc);
    testLimits("s", &Integers::s);
    testLimits("i", &Integers::i);
    testLimits("l", &Integers::l);
    testLimits("ll", &Integers::ll);
    testLimits("uc", &Integers::uc);
    testLimits("us", &Integers::us);
    testLimits("u", &Integers::u);
    testLimits("ul", &Integers::ul);
    testLimits("ull", &Integers::ull);
    testLimits("i8", &Integers::i8);
    testLimits("i16", &Integers::i16);
    testLimits("i32", &Integers::i32);
    testLimits("i64", &Integers::i64);
    testLimits("ip", &Integers::ip);
    testLimits("pd", &Integers::pd);

    // Minimum and maximum values must survive serialization
    for (bool max : { false, true }) {
        Integers i = limits(max), o = { };
        std::string json;
        CHECK_RESULT(Serializer::serialize(json, i));
        DUMP_JSON("integer-limits", json);
        CHECK_RESULT(Parser::parse(o, json.c_str()));
        CHECK(o == i);
    }
}
