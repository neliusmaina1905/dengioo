#basic window
add_executable(testdengioo-window-basic
        window-basic.c)
target_link_libraries(testdengioo-window-basic
        dengioo-core dengioo-utils)
set_property(TARGET testdengioo-window-basic PROPERTY C_STANDARD 99)

#window with glClearColor
add_executable(testdengioo-window-colored
        window-colored.c
        )
target_link_libraries(testdengioo-window-colored
        dengioo-core dengioo-utils)
set_property(TARGET testdengioo-window-colored PROPERTY C_STANDARD 99)

#windows sharing a texture object (gui fontmap)
add_executable(testdengioo-window-shared
        window-shared.c
        )
target_link_libraries(testdengioo-window-shared
        dengioo-core dengioo-utils dengioo-gui)
set_property(TARGET testdengioo-window-shared PROPERTY C_STANDARD 99)
