#a scene lit with normals only
add_executable(testdengioo-lighting-normals
        lighting-normals.c
        )
target_link_libraries(testdengioo-lighting-normals
        dengioo-core dengioo-utils)
set_property(TARGET testdengioo-lighting-normals PROPERTY C_STANDARD 99)

#a scene lit with normals + dirlight and shadow, gui debugs shadowmap
add_executable(testdengioo-lighting-dirlight
        lighting-dirlight.c
        )
target_link_libraries(testdengioo-lighting-dirlight
        dengioo-core dengioo-utils dengioo-gui)
set_property(TARGET testdengioo-lighting-dirlight PROPERTY C_STANDARD 99)

#a scene lit with normals + pointlight and shadow, gui debugs shadowmap?
add_executable(testdengioo-lighting-pointlight
        lighting-pointlight.c
        )
target_link_libraries(testdengioo-lighting-pointlight
        dengioo-core dengioo-utils dengioo-gui)
set_property(TARGET testdengioo-lighting-pointlight PROPERTY C_STANDARD 99)

#a scene lit with normals + spotlight and shadow, gui debugs shadowmap?
add_executable(testdengioo-lighting-spotlight
        lighting-spotlight.c
        )
target_link_libraries(testdengioo-lighting-spotlight
        dengioo-core dengioo-utils dengioo-gui)
set_property(TARGET testdengioo-lighting-spotlight PROPERTY C_STANDARD 99)

# test standard shader
add_executable(testdengioo-lighting-standard
        lighting-standard.c)
target_link_libraries(testdengioo-lighting-standard
        dengioo-core dengioo-utils dengioo-gui dengioo-model)
set_property(TARGET testdengioo-lighting-standard PROPERTY C_STANDARD 99)

# normal mapping with pointlight
add_executable(testdengioo-lighting-normalmap
        lighting-normalmap.c)
target_link_libraries(testdengioo-lighting-normalmap
        ${dengioo})
set_property(TARGET testdengioo-lighting-normalmap PROPERTY C_STANDARD 99)

if(UNIX)
    target_link_libraries(testdengioo-lighting-standard m)
    target_link_libraries(testdengioo-lighting-spotlight m)
endif()
