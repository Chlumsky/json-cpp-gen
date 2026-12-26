
#include "../common.h"
#include "structures.h"
#include <optional-values/Parser.h>
#include <optional-values/Serializer.h>

using namespace optional_values;

template <typename T>
static void testPartialPod(const T &pod) {
    CHECK(pod);
    if (pod)
        CHECK(pod->a == 0 && pod->b == 7 && pod->c == 0);
}

void test_optional_values() {
    const char *const inputJson = "{"
        "\"oneWord\":1,"
        "\"twoWords\":-2,"
        "\"threeWords\":3,"
        "\"byte\":4,"
        "\"real\":5.5,"
        "\"pointer\":6"
    "}";
    Main x;
    CHECK_RESULT(Parser::parse(x, inputJson));
    CHECK(x.oneWord == 1);
    CHECK(x.twoWords == -2);
    CHECK(x.threeWords == 3u);
    CHECK(x.byte == 4);
    CHECK(x.real == 5.5l);
    CHECK(x.pointer && *x.pointer == 6);
    CHECK(!x.uniquePod && !x.sharedPod && !x.optionalPod);
    std::string json;
    CHECK_RESULT(Serializer::serialize(json, x));
    DUMP_JSON("optional-values", json);
    CHECK(json == inputJson);

    // Members missing in JSON must be zero
    CHECK_RESULT(Parser::parse(x, "{\"uniquePod\":{\"b\":7},\"sharedPod\":{\"b\":7},\"optionalPod\":{\"b\":7}}"));
    testPartialPod(x.uniquePod);
    testPartialPod(x.sharedPod);
    testPartialPod(x.optionalPod);

    CHECK_RESULT(Parser::parse(x, "{\"twoWords\":null,\"uniquePod\":null}"));
    CHECK(!x.twoWords && !x.uniquePod);
}
