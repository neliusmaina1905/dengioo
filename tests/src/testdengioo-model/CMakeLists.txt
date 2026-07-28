# load wavefront obj file format
add_executable(testdengioo-model-obj
        model-obj.c)
target_link_libraries(testdengioo-model-obj
        dengioo-core dengioo-utils dengioo-gui dengioo-model)
set_property(TARGET testdengioo-model-obj PROPERTY C_STANDARD 99)

