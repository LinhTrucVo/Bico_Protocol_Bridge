cmake_minimum_required(VERSION 3.21.0)

# One executable per unit test file: add a block like this one for test<Comp><Name>.cpp of <comp><Name>Unit.c.
# The mock includes 5_src/configServiceUnit.c, so the unit source is not listed here.
add_executable(testConfigService
    ${CMAKE_CURRENT_SOURCE_DIR}/testConfigService.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/mockConfigService.c
    ${CMAKE_CURRENT_SOURCE_DIR}/fake/fakeStorageService.c
    ${CMAKE_CURRENT_SOURCE_DIR}/fake/fakeIoPort.c
)

target_include_directories(testConfigService
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/fake
    ${CMAKE_CURRENT_SOURCE_DIR}/mock
    ${CMAKE_CURRENT_SOURCE_DIR}/../../3_inc
    ${CMAKE_CURRENT_SOURCE_DIR}/../../4_config
    ${CMAKE_CURRENT_SOURCE_DIR}/../../5_src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../storageService/3_inc
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../../driverPackage/ioDriver/3_inc
)

target_compile_definitions(testConfigService PRIVATE GTESTING)

gtest_discover_tests(testConfigService
    EXTRA_ARGS --gtest_shuffle
    XML_OUTPUT_DIR ${CMAKE_BINARY_DIR}/output/gtest)
