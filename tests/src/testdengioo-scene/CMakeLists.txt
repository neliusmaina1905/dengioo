# test ecs
add_executable(testdengioo-scene-ecs
        scene-ecs.c)
target_link_libraries(testdengioo-scene-ecs
        dengioo-core dengioo-script dengioo-utils dengioo-gui dengioo-scene dengioo-model dengioo_glue_lib)
set_property(TARGET testdengioo-scene-ecs PROPERTY C_STANDARD 99)
