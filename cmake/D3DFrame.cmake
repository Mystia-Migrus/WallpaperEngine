set(_D3DFRAME_ROOT "${PROJECT_TOOLS_ROOT}/D3DFrame")

include("${PROJECT_CMAKE_ROOT}/cmake_helper.cmake")

if(EXISTS "${_D3DFRAME_ROOT}/CMakeLists.txt")
    add_subdirectory("${_D3DFRAME_ROOT}")
else()
    set(target "utils::D3DFrame")

    file(GLOB _D3DFRAME_SRC CONFIGURE_DEPENDS "${_D3DFRAME_ROOT}/src/*.cpp")
    add_library(D3DFrame STATIC ${_D3DFRAME_SRC})
    add_library(${target} ALIAS D3DFrame)

    target_include_directories(D3DFrame PUBLIC "${_D3DFRAME_ROOT}/includes")

    set_target_properties(D3DFrame PROPERTIES
    COMPILE_PDB_NAME "D3DFrame"
    COMPILE_PDB_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/pdb/$<CONFIG>"      # $<CONFIG>: Debug Or Release
    )

    target_link_libraries(D3DFrame utils::Agility utils::DirectXTK)
endif()