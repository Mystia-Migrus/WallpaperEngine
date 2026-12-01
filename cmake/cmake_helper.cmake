function(helper_prebuild NAME)
    set(opts)
    set(oneValue "DEBUG_LIBRARY" "RELEASE_LIBRARY" "LIBRARY")
    set(multiValue "INCLUDES" "INTERFACE_LINK_LIBS")
    
    # 参数解析: 生成 ARG_<ParameterName> 的变量
    cmake_parse_arguments(ARG "${opts}" "${oneValue}" "${multiValue}" ${ARGN})

    set(target "utils::${NAME}")
    add_library(${target} UNKNOWN IMPORTED)

    # 库生成
    if(ARG_LIBRARY)
        # Release/Debug 同库
        set_target_properties(${target} PROPERTIES IMPORTED_LOCATION "${ARG_LIBRARY}")
    else()
        if(ARG_RELEASE_LIBRARY)
            set_target_properties(${target} PROPERTIES
                IMPORTED_LOCATION "${ARG_RELEASE_LIBRARY}"                  # 库的导入位置
                IMPORTED_LOCATION_RELEASE "${ARG_RELEASE_LIBRARY}"          
                IMPORTED_LOCATION_RELWITHDEBINFO "${ARG_RELEASE_LIBRARY}"
                IMPORTED_LOCATION_MINSIZEREL "${ARG_RELEASE_LIBRARY}"
            )
        endif()
        if(ARG_DEBUG_LIBRARY)
            set_target_properties(${target} PROPERTIES 
                IMPORTED_LOCATION_DEBUG "${ARG_DEBUG_LIBRARY}"
            )
            if(NOT ARG_RELEASE_LIBRARY)
                set_target_properties(${target} PROPERTIES 
                    IMPORTED_LOCATION "${ARG_DEBUG_LIBRARY}"
                )
            endif()
        endif()
    endif()

    # 库头文件
    if(ARG_INCLUDES)
        set_target_properties(${target} PROPERTIES 
            INTERFACE_INCLUDE_DIRECTORIES "${ARG_INCLUDES}"
        )
    endif()

    # 库依赖
    if(ARG_INTERFACE_LINK_LIBS)
        set_target_properties(${target} PROPERTIES
            INTERFACE_LINK_LIBRARIES "${ARG_INTERFACE_LINK_LIBS}"
        )
    endif()

endfunction()

function(helper_copy_runtime_dll TARGET_NAME SRC_PATH DEST_SUBDIR)

add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory 
    "$<TARGET_FILE_DIR:${TARGET_NAME}>/${DEST_SUBDIR}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${SRC_PATH}"
    "$<TARGET_FILE_DIR:${TARGET_NAME}>/${DEST_SUBDIR}"
    COMMENT "Copy ${SRC_PATH}"
)
endfunction()