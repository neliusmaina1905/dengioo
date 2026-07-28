#a 3d plane
add_executable(testdengioo-3d-plane
        3d-plane.c
        )
target_link_libraries(testdengioo-3d-plane
        dengioo-core dengioo-utils)
set_property(TARGET testdengioo-3d-plane PROPERTY C_STANDARD 99)

#a 3d plane textured
add_executable(testdengioo-3d-plane-textured
        3d-plane-textured.c
        )
target_link_libraries(testdengioo-3d-plane-textured
        dengioo-core dengioo-utils)
set_property(TARGET testdengioo-3d-plane-textured PROPERTY C_STANDARD 99)
