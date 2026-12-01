set(_GTEST_ROOT "${PROJECT_TOOLS_ROOT}/gtest")

set(_GTEST_DEBUG "${_GTEST_ROOT}/libs/Debug/gmock.lib" "${_GTEST_ROOT}/libs/Debug/gtest.lib")

include("${PROJECT_CMAKE_ROOT}/cmake_helper.cmake")

helper_prebuild(GTest
    DEBUG_LIBRARY "${_GTEST_DEBUG}"
    INCLUDES "${_GTEST_ROOT}/includes"
)
