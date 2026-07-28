#utils
add_subdirectory(src/testdengioo-utils "utils-build")
add_subdirectory(src/testdengioo-nogui "nogui-build")

#executables for desktop
if(NOT ANDROID_NDK)
add_subdirectory(src/testdengioo-camera "camera-build")
add_subdirectory(src/testdengioo-cube "cube-build")
add_subdirectory(src/testdengioo-dengioo "dengioo-build")
add_subdirectory(src/testdengioo-gui "gui-build")
add_subdirectory(src/testdengioo-input "input-build")
add_subdirectory(src/testdengioo-lighting "lighting-build")
add_subdirectory(src/testdengioo-model "model-build")
add_subdirectory(src/testdengioo-plane "plane-build")
add_subdirectory(src/testdengioo-quad "quad-build")
add_subdirectory(src/testdengioo-scene "scene-build")
add_subdirectory(src/testdengioo-tooling "tooling-build")
add_subdirectory(src/testdengioo-triangle "triangle-build")
add_subdirectory(src/testdengioo-window "window-build")
add_subdirectory(src/testdengioo-script "script-build")
endif()

get_directory_property(subdirs SUBDIRECTORIES)
foreach(subdir ${subdirs})
    get_directory_property(dir_tgts DIRECTORY ${subdir} BUILDSYSTEM_TARGETS)
    set_target_properties(${dir_tgts} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin"
        )


    install(TARGETS ${dir_tgts} DESTINATION ${tests_install_dir})
endforeach()
if(MINGW)
    set(exe testdengioo-scene-ecs)
    set(ext exe)
    set(cwd ${PROJECT_SOURCE_DIR}/deps)
    configure_file(${PROJECT_SOURCE_DIR}/tools/mingw/mingw_copylibs_install.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/testdengioo-scene-ecs_install.cmake @ONLY)
    install(SCRIPT  ${CMAKE_CURRENT_BINARY_DIR}/testdengioo-scene-ecs_install.cmake)
endif()



