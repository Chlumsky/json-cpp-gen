
#pragma once

#include <cstddef>
#include <cstring>
#include <memory>
#include <optional>

namespace optional_values {

struct Pod {
    int a;
    int b;
    double c;

    // Fills memory with garbage so that uninitialized members can be detected
    static void *operator new(std::size_t size) { return memset(::operator new(size), 0x55, size); }
};

struct Main {
    std::optional<int> oneWord;
    std::optional<long long> twoWords;
    std::optional<unsigned long long> threeWords;
    std::optional<unsigned char> byte;
    std::optional<long double> real;
    std::shared_ptr<unsigned long> pointer;
    std::unique_ptr<Pod> uniquePod;
    std::shared_ptr<Pod> sharedPod;
    std::optional<Pod> optionalPod;
};

}
