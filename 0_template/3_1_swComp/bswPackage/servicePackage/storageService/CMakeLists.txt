cmake_minimum_required(VERSION 3.21.0)

add_library(storageService STATIC
    5_src/storageServiceUnit.c
)

target_include_directories(storageService PUBLIC
    3_inc
    4_config
)
