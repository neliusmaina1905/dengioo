function (dengioo_add_lib target desc)
    set(DENGIOO_DLL_FILENAME "${target}.dll")
    set(DENGIOO_DLL_FILEDESC "${desc}")
    configure_file(${PROJECT_SOURCE_DIR}/lib/dengioo-lib.rc.in src/${target}.rc)
    add_library(${target} 
        ${${target}-src}
        src/${target}.rc)
    set_target_properties(${target} PROPERTIES
        VERSION ${dengioo_VERSION_MAJOR}.${dengioo_VERSION_MINOR}
        SOVERSION ${dengioo_VERSION_MAJOR}
        POSITION_INDEPENDENT_CODE ON
        C_STANDARD 99)
    if(WIN32)
        set_target_properties(${target} PROPERTIES PREFIX "")
    endif()
    target_sources(
        ${target} PUBLIC
        FILE_SET target_hdr_set
        TYPE HEADERS
        BASE_DIRS include
        FILES ${${target}-hdr}
    )
    target_include_directories(${target} PRIVATE ${${target}-incl})
    target_link_libraries(${target} PRIVATE ${${target}-link})
    install(TARGETS ${target} DESTINATION lib
        FILE_SET target_hdr_set DESTINATION include/dengioo-${DENGIOO_VERSION}/lib)
endfunction()
