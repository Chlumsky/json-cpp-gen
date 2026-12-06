
#include "../common.h"
#include <name-aliases/Parser.h>
#include <name-aliases/Serializer.h>
#include <string>

using namespace name_aliases;

static const char *const EXPECTED_JSON =
    "{\"color\":\"dark blue\",\"shape\":\"square\","
    "\"derived\":{\"protected\":1,\"common\":2,\"value-with-dashes\":3},"
    "\"override\":{\"overridden\":4,\"common\":5,\"X\":6},"
    "\"quote\\\" backslash\\\\ slash\\/ ctrl\\t\\u0001 \xc3\xa9 \?\?= end\":\"s\","
    "\"\":7,\"unchanged\":8,"
    "\"colorMap\":{\"red\":9,\"green\":10},"
    "\"colors\":[\"red\",\"green\",\"dark blue\"]}";

void test_name_aliases() {
    Main i, o;
    i.color = Color::DARK_BLUE;
    i.shape = SQUARE;
    i.derived.bProtected = 1;
    i.derived.shared = 2;
    i.derived.valueWithDashes = 3;
    i.override.bProtected = 4;
    i.override.shared = 5;
    i.override.x = 6;
    i.special = "s";
    i.empty = 7;
    i.unchanged = 8;
    i.colorMap[Color::RED] = 9;
    i.colorMap[Color::GREEN] = 10;
    i.colors = { Color::RED, Color::GREEN, Color::DARK_BLUE };
    std::string json;
    CHECK_RESULT(Serializer::serialize(json, i));
    DUMP_JSON("name-aliases", json);
    CHECK(json == EXPECTED_JSON);
    CHECK_RESULT(Parser::parse(o, json.c_str()));
    CHECK(o == i);

    // Same name with different escaping
    o = Main();
    std::string alternative = EXPECTED_JSON;
    alternative.replace(alternative.find("slash\\/"), 7, "slash/");
    alternative.replace(alternative.find("\xc3\xa9"), 2, "\\u00E9");
    CHECK_RESULT(Parser::parse(o, alternative.c_str()));
    CHECK(o == i);

    // Original C++ names are no longer recognized
    CHECK(Parser::parse(o, "{\"color\":\"DARK_BLUE\"}").type == Parser::Error::UNKNOWN_ENUM_VALUE);
    CHECK(Parser::parse(o, "{\"unchanged\":8,\"empty\":7}").type == Parser::Error::UNKNOWN_KEY);
}
