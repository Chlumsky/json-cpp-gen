
#pragma once

#include "../shared/shared-types.h"

namespace config_chaining {

struct Point {
    shared::Id x, y;

    bool operator==(const Point &) const = default;
};

}
