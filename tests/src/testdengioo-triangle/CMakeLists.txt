#an isosceles triangle
add_executable(testdengioo-2d-triangle
        2d-triangle.c
        )
target_link_libraries(testdengioo-2d-triangle
        dengioo-core dengioo-utils)
set_property(TARGET testdengioo-2d-triangle PROPERTY C_STANDARD 99)

#an isosceles triangle textured
add_executable(testdengioo-2d-triangle-textured
        2d-triangle-textured.c
        )
target_link_libraries(testdengioo-2d-triangle-textured
        dengioo-core dengioo-utils)
set_property(TARGET testdengioo-2d-triangle-textured PROPERTY C_STANDARD 99)

#an isosceles triangle textured + is 3D
add_executable(testdengioo-3d-triangle-textured
        3d-triangle-textured.c
        )
target_link_libraries(testdengioo-3d-triangle-textured
        dengioo-core dengioo-utils)
set_property(TARGET testdengioo-3d-triangle-textured PROPERTY C_STANDARD 99)

