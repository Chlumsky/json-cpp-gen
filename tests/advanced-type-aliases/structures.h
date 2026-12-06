
#pragma once

#include <optional>

namespace advanced_type_aliases {

struct Point {
    int x, y;

    bool operator==(const Point &) const = default;
};

}

#include "opaque.h"

namespace advanced_type_aliases {

struct MainStruct {
    String str;
    IntVector intVector;
    List<String> list;
    Text text;
    Dict dict;
    Matrix matrix;
    byte b;
    real r;
    Points points;
    std::map<String, IntVector> map;
    std::optional<IntVector> optionalIntVector;
    IntVector intVectors[2];

    bool operator==(const MainStruct &) const = default;
};

}
