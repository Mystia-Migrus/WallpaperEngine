include("${PROJECT_CMAKE_ROOT}/cmake_helper.cmake")

set(PROJECT_TOOLS_ROOT "${PROJECT_ROOT_PATH}/utils" CACHE PATH "第三方库根目录")		# 项目第三方库目录

#--------------------------------------------------------
# 按需添加

include(${PROJECT_CMAKE_ROOT}/agilitySDK.cmake)
include(${PROJECT_CMAKE_ROOT}/DirectXTK.cmake)
include(${PROJECT_CMAKE_ROOT}/D3DFrame.cmake)
include(${PROJECT_CMAKE_ROOT}/gtest.cmake)