# *************************************************************
#	该文件为适用于 Direct3D 12 项目构建的 CMake 构建文件
# *************************************************************
# TODO:
# 1. 去硬编码路径
# 2. 改 taget 级依赖
# 3. 修复 Debug/Release 选择

# 最低 CMake 版本需求
cmake_minimum_required(VERSION 4.0)
project(WallParperEngine)

# 内部变量配置
set(PROJECT_NAME "WallParperEngine" CACHE STRING "项目名称")							# 项目名
set(PROJECT_VERSION "1.0.0" CACHE STRING "项目版本")									# 项目版本
set(PROJECT_ROOT_PATH ${CMAKE_SOURCE_DIR} CACHE PATH "项目根目录")						# 项目根目录
set(PROJECT_BIN_PATH ${CMAKE_BINARY_DIR} CACHE PATH "项目 Build 目录")					# 项目 build 目录
set(PROJECT_CMAKE_ROOT "${PROJECT_ROOT_PATH}/cmake" CACHE PATH "CMake 文件根目录")

# 全局编译选项配置
if(MSVC)
    add_compile_options(/FS /utf-8 /std:c++17)
endif()

# 第三方模块
include(${PROJECT_CMAKE_ROOT}/cmake_helper.cmake)
include(${PROJECT_CMAKE_ROOT}/utils.cmake)

# 内部子模块
set(PROJECT_SUBDIRECTORY_LIBRARIES "")
file(GLOB SRC_SUBDIRS CONFIGURE_DEPENDS LIST_DIRECTORIES true
    "${PROJECT_ROOT_PATH}/src/*"
)

foreach(SRC_SUBDIR IN LISTS SRC_SUBDIRS)
    if(IS_DIRECTORY "${SRC_SUBDIR}" AND EXISTS "${SRC_SUBDIR}/CMakeLists.txt")
        add_subdirectory("${SRC_SUBDIR}")
    endif()
endforeach()

# 配置文件
configure_file("${PROJECT_ROOT_PATH}/config.h.in" "${PROJECT_BIN_PATH}/config.h")

# 打印基本信息
message(STATUS "--------------- BASE INFO -----------------")
message(STATUS "Windows SDK Path: ${WINDOWS_SDK_PATH}")
message(STATUS "Windows SDK Version: ${WINDOWS_SDK_VERSION}")
message(STATUS "Proejct Tools Path: ${PROJECT_TOOLS_ROOT}")
message(STATUS "Project Path: ${PROJECT_ROOT_PATH}")
message(STATUS "Project Binary Path: ${PROJECT_BIN_PATH}")

message(STATUS "------------- PROJECT INFO ----------------")
message(STATUS "Project Name: ${PROJECT_NAME}")
message(STATUS "Project Version: ${PROJECT_VERSION}")

message(STATUS "---------Building source files...----------")

configure_file(
	"${PROJECT_ROOT_PATH}/config.h.in"
	"${PROJECT_BIN_PATH}/config.h"
)

# 编译源文件
# 主程序
file(GLOB BUILD_ALL_SOURCES "${PROJECT_ROOT_PATH}/src/*.cpp")

add_executable(${PROJECT_NAME} ${BUILD_ALL_SOURCES})

set_target_properties(${PROJECT_NAME} PROPERTIES
    COMPILE_PDB_NAME "${PROJECT_NAME}"
    COMPILE_PDB_OUTPUT_DIRECTORY "${PROJECT_BIN_PATH}/pdb/$<CONFIG>"
)

target_include_directories(${PROJECT_NAME} PRIVATE "${PROJECT_ROOT_PATH}/includes")

target_link_options(${PROJECT_NAME} PRIVATE "/Subsystem:WINDOWS")

target_link_libraries(${PROJECT_NAME} PRIVATE
	${PROJECT_SUBDIRECTORY_LIBRARIES}
	utils::D3DFrame
	utils::DirectXTK
)

attach_aigility(${PROJECT_NAME})

# 测试程序
set(PROJECT_TEST_NAME "${PROJECT_NAME}_Test")
file(GLOB BUILD_ALL_TEST_SOURCES "${PROJECT_ROOT_PATH}/test/*.cpp")

if(BUILD_ALL_TEST_SOURCES)
	add_executable(${PROJECT_TEST_NAME} $<$<CONFIG:Debug>:${BUILD_ALL_TEST_SOURCES}>)

	set_target_properties(${PROJECT_TEST_NAME} PROPERTIES
		COMPILE_PDB_NAME ${PROJECT_TEST_NAME}
		COMPILE_PDB_OUTPUT_DIRECTORY "${PROJECT_BIN_PATH}/pdb/$<CONFIG>"
	)
	target_link_libraries(${PROJECT_TEST_NAME} PRIVATE
		${PROJECT_SUBDIRECTORY_LIBRARIES}
		utils::D3DFrame
		utils::DirectXTK
		utils::GTest
	)

	attach_aigility(${PROJECT_TEST_NAME})
endif()
