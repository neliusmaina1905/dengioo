# render some text in < 10 lines
add_executable(testdengioo-dengioo-verybasic
        dengioo-verybasic.c)
target_link_libraries(testdengioo-dengioo-verybasic
        ${dengioo})
set_property(TARGET testdengioo-dengioo-verybasic PROPERTY C_STANDARD 99)
