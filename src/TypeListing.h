
#pragma once

#include <string>
#include <vector>

struct TypeListing {

    struct Member {
        std::string name;
        std::string jsonName;
        std::string type;
    };

    struct Structure {
        std::string name;
        std::vector<std::string> bases;
        std::vector<Member> members;
    };

    struct EnumValue {
        std::string name;
        std::string jsonName;
    };

    struct Enum {
        std::string name;
        std::vector<EnumValue> values;
    };

    std::vector<Structure> structures;
    std::vector<Enum> enums;

};
