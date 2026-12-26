
#include "common.h"

int testFailures = 0;

void test_basic_case();
void test_nested_type_alias();
void test_reverse_order_inputs();
void test_multipass_1();
void test_multipass_2();
void test_multipass_3();
void test_namespaces();
void test_type_aliases();
void test_advanced_type_aliases();
void test_integer_limits();
void test_recursion_limit();
void test_header_syntax();
void test_name_collisions();
void test_config_chaining();
void test_name_aliases();
void test_type_listing();
void test_optional_values();
void test_error_cases();

int main() {
    test_basic_case();
    test_nested_type_alias();
    test_reverse_order_inputs();
    test_multipass_1();
    test_multipass_2();
    test_multipass_3();
    test_namespaces();
    test_type_aliases();
    test_advanced_type_aliases();
    test_integer_limits();
    test_recursion_limit();
    test_header_syntax();
    test_name_collisions();
    test_config_chaining();
    test_name_aliases();
    test_type_listing();
    test_optional_values();
    test_error_cases();
    if (testFailures)
        fprintf(stderr, "\nTESTS FAILED %d TIMES!\n", testFailures);
    else
        fprintf(stderr, "\nAll tests successful\n");
    return testFailures;
}
