#text w/ window coordinates
add_executable(testdengioo-gui-textwindow
        textwindow.c
        )
target_link_libraries(testdengioo-gui-textwindow
        dengioo-core dengioo-utils dengioo-gui)
set_property(TARGET testdengioo-gui-textwindow PROPERTY C_STANDARD 99)

#simple textured panels + some text
add_executable(testdengioo-gui-panel
        panel.c
        )
target_link_libraries(testdengioo-gui-panel
        dengioo-core dengioo-utils dengioo-gui)
set_property(TARGET testdengioo-gui-panel PROPERTY C_STANDARD 99)

#its a panel with text and input checks
add_executable(testdengioo-gui-button
        button.c
        )
target_link_libraries(testdengioo-gui-button
        dengioo-core dengioo-utils dengioo-gui)
set_property(TARGET testdengioo-gui-button PROPERTY C_STANDARD 99)

#load a embedded font
add_executable(testdengioo-gui-embfonts
        embfonts.c
        )
target_link_libraries(testdengioo-gui-embfonts
        dengioo-core dengioo-utils dengioo-gui)
set_property(TARGET testdengioo-gui-embfonts PROPERTY C_STANDARD 99)

#text benchmark
add_executable(testdengioo-gui-textbench
        textbench.c
        )
target_link_libraries(testdengioo-gui-textbench
        ${dengioo})
set_property(TARGET testdengioo-gui-textbench PROPERTY C_STANDARD 99)
