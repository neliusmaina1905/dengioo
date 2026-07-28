#a 4 point-quad covering the whole screen
add_executable(testdengioo-2d-quad
        2d-quad.c
        )
target_link_libraries(testdengioo-2d-quad
        dengioo-core dengioo-utils)
set_property(TARGET testdengioo-2d-quad PROPERTY C_STANDARD 99)

#a 4 point-quad covering the whole screen textured
add_executable(testdengioo-2d-quad-textured
        2d-quad-textured.c
        )
target_link_libraries(testdengioo-2d-quad-textured
        dengioo-core dengioo-utils)
set_property(TARGET testdengioo-2d-quad-textured PROPERTY C_STANDARD 99)


