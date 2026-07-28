#input basics
add_executable(testdengioo-input-basic
        input-basic.c
        )
target_link_libraries(testdengioo-input-basic
        dengioo-core dengioo-utils)
set_property(TARGET testdengioo-input-basic PROPERTY C_STANDARD 99)
