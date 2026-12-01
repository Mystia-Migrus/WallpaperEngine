set(_AGILITY_ROOT "${PROJECT_TOOLS_ROOT}/agility")

include("${PROJECT_CMAKE_ROOT}/cmake_helper.cmake")

add_library(Agility INTERFACE)
add_library(utils::Agility ALIAS Agility)

target_include_directories(Agility SYSTEM BEFORE INTERFACE "${_AGILITY_ROOT}" "${_AGILITY_ROOT}/directx" "${_AGILITY_ROOT}/directx/d3dx12")

function(attach_aigility TARGET_NAME)
    helper_copy_runtime_dll(${TARGET_NAME} "${_AGILITY_ROOT}/bin/x64/D3D12Core.dll" "D3D12")
    helper_copy_runtime_dll(${TARGET_NAME} "${_AGILITY_ROOT}/bin/x64/d3d12SDKLayers.dll" "D3D12")
endfunction()