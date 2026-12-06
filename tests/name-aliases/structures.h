
#pragma once

#include <string>
#include <vector>
#include <map>
#include "../common.h"

namespace name_aliases {

enum class Color {
    RED,
    GREEN,
    DARK_BLUE
};

enum Shape {
    CIRCLE,
    SQUARE
};

struct Base {
    int bProtected;
    int shared;
    AUTO_EQ(Base);
};

struct Derived : Base {
    int valueWithDashes;
    AUTO_EQ(Derived);
};

struct Override : Base {
    int x;
    AUTO_EQ(Override);
};

struct Main {
    Color color;
    Shape shape;
    Derived derived;
    Override override;
    std::string special;
    int empty;
    int unchanged;
    std::map<Color, int> colorMap;
    std::vector<Color> colors;
    AUTO_EQ(Main);
};

}
