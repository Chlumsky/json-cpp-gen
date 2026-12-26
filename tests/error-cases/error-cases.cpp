
#include "../common.h"
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <string>

// Runs json-cpp-gen and checks that it succeeds if expectedError is null or that it fails with the expected error message otherwise
static void testErrorCase(const char *config, const char *expectedError) {
    std::string logPath = ERROR_CASES_PATH "log.txt";
    std::string command = std::string("\"" JSON_CPP_GEN_PATH "\" \"" ERROR_CASES_PATH)+config+"\" 2> \""+logPath+"\"";
#ifdef _WIN32
    command = "\""+command+"\""; // outermost quotes are removed by cmd.exe
#endif
    bool success = !std::system(command.c_str());
    std::ifstream logFile(logPath, std::ios::binary);
    std::string log((std::istreambuf_iterator<char>(logFile)), std::istreambuf_iterator<char>());
    if (success != !expectedError || (expectedError && log.find(expectedError) == std::string::npos)) {
        fprintf(stderr, "FAILURE: error case '%s' %s, expected %s\n%s\n", config, success ? "succeeded" : "failed", expectedError ? expectedError : "success", log.c_str());
        ++testFailures;
    }
}

void test_error_cases() {
    testErrorCase("basic-alias-cycle.json", nullptr);
    testErrorCase("basic-inheritance-cycle.json", "Cyclic definition of type");
    testErrorCase("type-alias-cycle.json", "Cyclic alias");
    testErrorCase("config-cycle.json", "Cyclic configuration dependency");
    testErrorCase("missing-type.json", "Type 'Missing' not found");
    testErrorCase("incomplete-type.json", "Type 'Incomplete' is incomplete");
    testErrorCase("byte-order-mark.json", nullptr);
    testErrorCase("nonexistent.json", "Could not read configuration file");
    testErrorCase("", "Could not read configuration file"); // directory
}
