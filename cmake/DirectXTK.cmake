set(_DXTK_ROOT "${PROJECT_TOOLS_ROOT}/DirectXTK")
include("${PROJECT_CMAKE_ROOT}/cmake_helper.cmake")

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(_DXTK_DEBUG "${_DXTK_ROOT}/libs/DirectXTK.lib")
    set(_DXTK_RELEASE "${_DXTK_ROOT}/libs/DirectXTK_Release.lib")
else()
    set(_DXTK_DEBUG "${_DXTK_ROOT}/libs/DirectXTKx64.lib")
    set(_DXTK_RELEASE "${_DXTK_ROOT}/libs/DirectXTKx64_Release.lib")
endif()

if(NOT EXISTS ${_DXTK_DEBUG})
    message(FATAL_ERROR "DirectXTK 未找到: ${_DXTK_DEBUG}")
endif()

if(NOT EXISTS ${_DXTK_DEBUG})
    message(FATAL_ERROR "DirectXTK 未找到: ${_DXTK_RELEASE}")
endif()

helper_prebuild(DirectXTK
    DEBUG_LIBRARY "${_DXTK_DEBUG}"
    RELEASE_LIBRARY "${_DXTK_RELEASE}"
    INCLUDES "${_DXTK_ROOT}/includes"
)

