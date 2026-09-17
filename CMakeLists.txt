cmake_minimum_required(VERSION 3.9)
project(LibFishHash C CXX)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_OSX_DEPLOYMENT_TARGET 12.0)

add_library(
    FishHash
    STATIC
    FishHash.cpp
    3rdParty/blake3.c
    3rdParty/keccak.c
)

install(TARGETS FishHash DESTINATION .)

# Standalone correctness/determinism self-test (built only when this dir is the top project).
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    add_executable(fdcxhash_selftest fdcxhash_selftest.cpp)
    target_link_libraries(fdcxhash_selftest FishHash)
endif()
