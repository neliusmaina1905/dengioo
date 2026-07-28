# test foward camera
add_executable(testdengioo-camera-foward
        camera-foward.c)
target_link_libraries(testdengioo-camera-foward
        dengioo-core dengioo-utils dengioo-gui)
set_property(TARGET testdengioo-camera-foward PROPERTY C_STANDARD 99)
