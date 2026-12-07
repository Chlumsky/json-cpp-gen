
#include "../common.h"
#include <type-listing/Parser.h>
#include <type-listing/Serializer.h>
#include <cstdio>
#include <string>
#include <vector>

namespace {

struct ExpectedMember {
    const char *name;
    const char *jsonName;
    const char *type;
};

struct ExpectedValue {
    const char *name;
    const char *jsonName;
};

const TypeListing::Structure *findStructure(const TypeListing &listing, const std::string &name) {
    for (const TypeListing::Structure &structure : listing.structures) {
        if (structure.name == name)
            return &structure;
    }
    fprintf(stderr, "Structure %s not listed\n", name.c_str());
    return nullptr;
}

const TypeListing::Enum *findEnum(const TypeListing &listing, const std::string &name) {
    for (const TypeListing::Enum &listedEnum : listing.enums) {
        if (listedEnum.name == name)
            return &listedEnum;
    }
    fprintf(stderr, "Enum %s not listed\n", name.c_str());
    return nullptr;
}

void checkStructure(const TypeListing &listing, const char *name, const std::vector<std::string> &bases, const std::vector<ExpectedMember> &members) {
    const TypeListing::Structure *structure = findStructure(listing, name);
    CHECK(structure);
    if (!structure)
        return;
    CHECK(structure->bases == bases);
    CHECK(structure->members.size() == members.size());
    for (size_t i = 0; i < structure->members.size() && i < members.size(); ++i) {
        const TypeListing::Member &member = structure->members[i];
        if (!(member.name == members[i].name && member.jsonName == members[i].jsonName && member.type == members[i].type)) {
            fprintf(stderr, "Member %s::%s listed as \"%s\", \"%s\"\n", name, members[i].name, member.jsonName.c_str(), member.type.c_str());
            CHECK(!"Member mismatch");
        }
    }
}

void checkEnum(const TypeListing &listing, const char *name, const std::vector<ExpectedValue> &values) {
    const TypeListing::Enum *listedEnum = findEnum(listing, name);
    CHECK(listedEnum);
    if (!listedEnum)
        return;
    CHECK(listedEnum->values.size() == values.size());
    for (size_t i = 0; i < listedEnum->values.size() && i < values.size(); ++i)
        CHECK(listedEnum->values[i].name == values[i].name && listedEnum->values[i].jsonName == values[i].jsonName);
}

}

void test_type_listing() {
    std::string json;
    FILE *file = fopen(TYPE_LISTING_PATH, "rb");
    CHECK(file);
    if (!file)
        return;
    char buffer[4096];
    for (size_t n; (n = fread(buffer, 1, sizeof(buffer), file)) > 0;)
        json.append(buffer, n);
    fclose(file);
    DUMP_JSON("type-listing", json);

    TypeListing listing;
    CHECK_RESULT(type_listing::Parser::parse(listing, json.c_str()));

    checkStructure(listing, "type_listing::Base", { }, {
        { "id", "ID", "int" },
        { "name", "baseName", "std::string" }
    });
    checkStructure(listing, "type_listing::Item", { "type_listing::Base" }, {
        { "id", "ID", "int" },
        { "type_listing::Base::name", "baseName", "std::string" },
        { "kind", "kind", "type_listing::Item::Kind" },
        { "name", "name", "std::string" },
        { "colors", "colors", "std::vector<type_listing::Color>" },
        { "values", "values", "std::map<std::string, double>" },
        { "count", "count", "std::optional<int>" },
        { "matrix", "matrix", "int[2][3]" },
        { "details", "details", "decltype(type_listing::Item::details)" },
        { "points", "points", "decltype(type_listing::Item::points[0])[4]" }
    });
    checkStructure(listing, "decltype(type_listing::Item::details)", { }, {
        { "flag", "FLAG", "bool" },
        { "state", "state", "decltype(decltype(type_listing::Item::details)::state)" }
    });
    checkStructure(listing, "decltype(type_listing::Item::points[0])", { }, {
        { "x", "x", "int" }
    });
    checkStructure(listing, "type_listing::Plain", { }, {
        { "a", "a", "float" }
    });
    checkStructure(listing, "type_listing::Root", { }, {
        { "items", "items", "std::vector<type_listing::Item>" },
        { "plain", "plain", "type_listing::Plain" }
    });
    // Input file with the TypeListing structure itself
    checkStructure(listing, "TypeListing", { }, {
        { "structures", "structures", "std::vector<TypeListing::Structure>" },
        { "enums", "enums", "std::vector<TypeListing::Enum>" }
    });
    CHECK(listing.structures.size() == 6+5);

    checkEnum(listing, "type_listing::Color", {
        { "RED", "red" },
        { "GREEN", "GREEN" },
        { "BLUE", "BLUE" }
    });
    checkEnum(listing, "type_listing::Item::Kind", {
        { "SMALL", "SMALL" },
        { "LARGE", "LARGE" }
    });
    checkEnum(listing, "decltype(decltype(type_listing::Item::details)::state)", {
        { "ON", "ON" },
        { "OFF", "OFF" }
    });
    CHECK(listing.enums.size() == 3);
}
