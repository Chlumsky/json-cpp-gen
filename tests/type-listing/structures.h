#pragma once
#include <string>
#include <vector>
#include <map>
#include <optional>

namespace type_listing {

enum class Color { RED, GREEN, BLUE };

struct Base {
    int id;
    std::string name;
};

struct Item : Base {
    enum Kind { SMALL, LARGE };
    Kind kind;
    std::string name;
    std::vector<Color> colors;
    std::map<std::string, double> values;
    std::optional<int> count;
    int matrix[2][3];
    struct {
        bool flag;
        enum { ON, OFF } state;
    } details;
    struct {
        int x;
    } points[4];
};

typedef struct {
    float a;
} Plain;

struct Root {
    std::vector<Item> items;
    Plain plain;
};

}
