
#include "../common.h"
#include <config-chaining/Parser.h>
#include <config-chaining/Serializer.h>
#include <string>

using namespace config_chaining;

// The configuration is split into config.json -> bases/base.json -> shared/shared.json.
// Structures are only included via the generated headers, which reference them through the rebased input paths.
void test_config_chaining() {
    Shape i, o;
    i.name = "triangle";
    i.points.elements = { { 1, 2 }, { 3, -4 }, { -5, 6 } };
    std::string json;
    CHECK_RESULT(Serializer::serialize(json, i));
    DUMP_JSON("config-chaining", json);
    CHECK_RESULT(Parser::parse(o, json.c_str()));
    CHECK(o == i);

    // ignoreExtraKeys overridden to true by config.json
    CHECK_RESULT(Parser::parse(o, "{\"name\":\"x\",\"extra\":1,\"points\":[]}"));
    // checkMissingKeys inherited from base.json
    CHECK(Parser::parse(o, "{\"name\":\"x\"}").type == Parser::Error::MISSING_KEY);
    // strictSyntaxCheck inherited from shared.json
    CHECK(Parser::parse(o, "{\"name\":\"x\",\"points\":[],}").type == Parser::Error::JSON_SYNTAX_ERROR);
}
