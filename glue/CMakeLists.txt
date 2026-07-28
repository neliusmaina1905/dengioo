# glue code


set(DENGIOO_INIT_CONF_VERSION "0.8.0")
configure_file(src/dengioo.ini.in dengioo.ini)
configure_file(src/dengioo.ini.h.in dengioo.ini.h)
dengioo_rc_compile(
    ${CMAKE_CURRENT_BINARY_DIR}/dengioo.ini
    ${CMAKE_CURRENT_BINARY_DIR}/dengioo.ini.c
    "-enb"
    )
set(dengioo_glue_src
    src/dengioo.c
    ${CMAKE_CURRENT_BINARY_DIR}/dengioo.ini.c
)
add_library(dengioo_glue_lib STATIC
    ${dengioo_glue_src})
set_target_properties(dengioo_glue_lib PROPERTIES
    POSITION_INDEPENDENT_CODE ON)
target_include_directories(dengioo_glue_lib PRIVATE
    ${CMAKE_CURRENT_BINARY_DIR})
set(dengioo_glue_lib_links dengioo-core dengioo-utils dengioo-gui dengioo-script)
if(UNIX)
    list(APPEND dengioo_glue_lib_links m)
endif()
target_link_libraries(dengioo_glue_lib PRIVATE ${dengioo_glue_lib_links})

install(TARGETS dengioo_glue_lib DESTINATION lib/dengioo-${DENGIOO_VERSION})
install(FILES ${dengioo_glue_src} DESTINATION lib/dengioo-${DENGIOO_VERSION}/dengioo_glue_lib)
install(DIRECTORY include/dengioo DESTINATION include/dengioo-${DENGIOO_VERSION}/glue)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/dengioo.ini.h DESTINATION include/dengioo-${DENGIOO_VERSION}/glue)
