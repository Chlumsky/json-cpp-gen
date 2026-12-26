set(INPUTS_PATH ${CMAKE_CURRENT_LIST_DIR}/)
set(GEN_OUT_PATH ${GEN_ROOT}/error-cases/)
list(APPEND TEST_FILES ${INPUTS_PATH}error-cases.cpp)

file(GLOB ERROR_CASE_CONFIGS RELATIVE ${INPUTS_PATH} ${INPUTS_PATH}*.json)
foreach (ERROR_CASE_CONFIG ${ERROR_CASE_CONFIGS})
    configure_file(${INPUTS_PATH}${ERROR_CASE_CONFIG} ${GEN_OUT_PATH}${ERROR_CASE_CONFIG})
endforeach()

# Generator is run by the test itself because it is expected to fail
set_source_files_properties(${INPUTS_PATH}error-cases.cpp PROPERTIES COMPILE_DEFINITIONS "JSON_CPP_GEN_PATH=\"$<TARGET_FILE:json-cpp-gen>\";ERROR_CASES_PATH=\"${GEN_OUT_PATH}\"")
