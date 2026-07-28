set(dengioo-script-src
src/script.c
)

set(dengioo-script-hdr
    include/dengioo-script/script.h
)

set(dengioo-script-link
    dengioo-core dengioo-utils)
set(dengioo-script_res)

set(modules_builddir "${CMAKE_CURRENT_BINARY_DIR}/python-modules/dengioo")
if(DENGIOO_HAS_PYTHON3)
    set(dengioo-script-py_modules
        inpt
        logging
        timer
        filesys
        common
        scene
    )
    foreach(module ${dengioo-script-py_modules})
        set(module_hdr ${CMAKE_CURRENT_SOURCE_DIR}/include/dengioo-script/python/modules/${module}module.h)
        if(EXISTS ${module_hdr})
            list(APPEND dengioo-script-hdr ${module_hdr})
        endif()
        add_library(${module}_obj OBJECT 
            src/python/modules/${module}module.c
        )

        # linker errors on mingw! borked until further norice!
        add_library(${module} SHARED
            $<TARGET_OBJECTS:${module}_obj>
        )

        if(WIN32)
            set_target_properties(${module} PROPERTIES 
                SUFFIX ".pyd"
            )
        endif()

        # we previously infiltrated site-packages(skill issue :D ) 
        # but we simply add the path to the modules build dir
        set_target_properties(${module} ${module}_obj PROPERTIES
            PREFIX ""
            LIBRARY_OUTPUT_DIRECTORY "${modules_builddir}"
            POSITION_INDEPENDENT_CODE ON
            C_STANDARD 99)
        target_link_libraries(${module} PRIVATE dengioo-core dengioo-utils 
            common_obj
            ${python3_LIBRARIES})

        list(APPEND dengioo-script-link ${module}_obj)
    endforeach()

    list(APPEND dengioo-script-src src/python/python.c)
    list(APPEND dengioo-script-hdr include/dengioo-script/python/python.h)
    list(APPEND dengioo-script_res src/python/importhook.py)
    list(APPEND dengioo-script-link ${python3_LIBRARIES})
endif()

foreach(res ${dengioo-script_res})
    set(inresname ${CMAKE_CURRENT_SOURCE_DIR}/${res})
    get_filename_component(barename ${res} NAME)
    set(outresname ${CMAKE_CURRENT_BINARY_DIR}/${barename}-res.c)
    add_custom_command(
        OUTPUT ${outresname}
        COMMAND dengioo-rc -enb ${inresname} ${outresname}
        DEPENDS ${inresname}
        VERBATIM
    )
    list(APPEND dengioo-script-src ${outresname})
endforeach()


dengioo_add_lib(dengioo-script "Scripting")

install(TARGETS ${dengioo-script-py_modules} DESTINATION lib/dengioo-${DENGIOO_VERSION}/python-modules/dengioo)
install(DIRECTORY src/python/stubs DESTINATION lib/dengioo-${DENGIOO_VERSION}/python-stubs)

# stdlib
if(MINGW AND DENGIOO_SCRIPTING_PYTHON AND NOT PYSRC)
    configure_file(${PROJECT_SOURCE_DIR}/tools/msys/pythonstdlib.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/pythonstdlib.cmake @ONLY)
    install(SCRIPT  ${CMAKE_CURRENT_BINARY_DIR}/pythonstdlib.cmake)
endif()
