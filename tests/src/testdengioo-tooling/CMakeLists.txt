# sliced 3d grid
add_executable(testdengioo-tooling-3dgrid
        3d-grid.c)
target_link_libraries(testdengioo-tooling-3dgrid
        dengioo-core dengioo-utils)
set_property(TARGET testdengioo-tooling-3dgrid PROPERTY C_STANDARD 99)

# 3d axis at 0,0,0
add_executable(testdengioo-tooling-3daxis
        3d-axis.c)
target_link_libraries(testdengioo-tooling-3daxis
        dengioo-core dengioo-utils)
set_property(TARGET testdengioo-tooling-3daxis PROPERTY C_STANDARD 99)

# pick something with framebuffer
add_executable(testdengioo-tooling-fbpick
        fbpick.c)
target_link_libraries(testdengioo-tooling-fbpick
        dengioo-core dengioo-utils dengioo-gui)
set_property(TARGET testdengioo-tooling-fbpick PROPERTY C_STANDARD 99)
if(UNIX)
    target_link_libraries(testdengioo-tooling-fbpick m)
endif()