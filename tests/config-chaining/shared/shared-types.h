
#pragma once

#include <vector>

namespace shared {

// Made known to the generator by a type alias in shared.json (which is overridden in the main configuration)
typedef int Id;

// Custom array container defined in shared.json
template <typename T>
struct List {
    std::vector<T> elements;

    bool operator==(const List &) const = default;
};

}
