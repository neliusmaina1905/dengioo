cmake_minimum_required(VERSION 3.10)

project(DengiooTest VERSION 0.1)
#export on create to prevent trimming by linker
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -u ANativeActivity_onCreate")

set(DENGIOO_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../../../../../")
set(DengiooRC_DIR ${DENGIOO_DIR}/build/dengioo-rc)
set(DENGIOO_BUILD "dengioo-build")

find_package(DengiooRC)
if(NOT DengiooRC_FOUND)
    message(FATAL_ERROR "Could not find DengiooRC. Ensure its been built in ${dengioorc_loc}")
endif()

add_subdirectory(
    ${DENGIOO_DIR} ${DENGIOO_BUILD}
)

#extract some important vars
get_directory_property(dengioo_incl DIRECTORY ${PROJECT_BINARY_DIR}/${DENGIOO_BUILD} INCLUDE_DIRECTORIES)
get_directory_property(dengioo DIRECTORY ${PROJECT_BINARY_DIR}/${DENGIOO_BUILD} DEFINITION dengioo)

#build bullet and nsl and resource
set(BULLETSRC ${DENGIOO_DIR}/deps/bullet3_src)
if(NOT EXISTS ${BULLETSRC}/CMakeLists.txt)
    message(FATAL_ERROR "we need submodule deps/bullet_src, update it to build. see deps/README.md in repo for help")
endif()

# now build app's shared lib
add_library(GFX SHARED
    #loader
    main.c

    #tests
    ${DENGIOO_DIR}/tests/src/testdengioo-lighting/lighting-normalmap.c
    ${DENGIOO_DIR}/tests/src/testdengioo-lighting/lighting-standard.c
    ${DENGIOO_DIR}/tests/src/testdengioo-gui/textbench.c
    ${DENGIOO_DIR}/tests/src/testdengioo-script/script-nslbullet-car.c
    ${DENGIOO_DIR}/tests/src/testdengioo-scene/scene-ecs.c

    #android glue
	${ANDROID_NDK}/sources/android/native_app_glue/android_native_app_glue.c
)
target_include_directories(GFX PRIVATE 
    ${dengioo_incl}
    ${BULLETSRC}/src
    ${ANDROID_NDK}/sources
    )
target_link_libraries(GFX PRIVATE ${dengioo} android log)

set(requested_nsl nsl-test nsl-bulletphysics-car)
foreach(nsl ${requested_nsl})
    set_target_properties(${nsl} PROPERTIES
        PREFIX ""
        SUFFIX ".nsl.so")
endforeach()

