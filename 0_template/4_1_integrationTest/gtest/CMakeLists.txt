cmake_minimum_required(VERSION 3.21.0)

set(SWCOMP_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../3_1_swComp)
set(CFG_SRV_DIR ${SWCOMP_DIR}/bswPackage/servicePackage/configService)
set(STO_SRV_DIR ${SWCOMP_DIR}/bswPackage/servicePackage/storageService)
set(IO_DRV_DIR ${SWCOMP_DIR}/bswPackage/driverPackage/ioDriver)

# Real sources of the integrated components. In a project the list comes from
# 3_1_swComp/bicoProtocolBridgeSwComp.cmake (BICO_PROTOCOL_BRIDGE_SWCOMP_SOURCES).
add_executable(integrationTest
    ${CFG_SRV_DIR}/5_src/configServiceUnit.c
    ${STO_SRV_DIR}/5_src/storageServiceUnit.c
    ${CMAKE_CURRENT_SOURCE_DIR}/integrationTestFeatureName1.cpp
    # Only the HAL is faked: its implementation is in the hardware workspace, not in 3_1_swComp.
    ${CMAKE_CURRENT_SOURCE_DIR}/fake/fakeIoPort.c
)

target_include_directories(integrationTest
    PUBLIC
    ${CFG_SRV_DIR}/3_inc
    ${CFG_SRV_DIR}/4_config
    ${CFG_SRV_DIR}/5_src
    ${STO_SRV_DIR}/3_inc
    ${STO_SRV_DIR}/4_config
    ${IO_DRV_DIR}/3_inc
    ${CMAKE_CURRENT_SOURCE_DIR}/fake
)

target_compile_definitions(integrationTest PRIVATE GTESTING)

gtest_discover_tests(integrationTest
    EXTRA_ARGS --gtest_shuffle
    XML_OUTPUT_DIR ${CMAKE_BINARY_DIR}/output/gtest)
