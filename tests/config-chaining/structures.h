
#pragma once

#include <string>
#include "bases/base-types.h"

namespace config_chaining {

struct Shape {
    std::string name;
    shared::List<Point> points;

    bool operator==(const Shape &) const = default;
};

}
