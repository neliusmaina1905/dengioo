#logging
add_executable(testdengioo-util-logging
        util-logging.c
    )
target_link_libraries(testdengioo-util-logging
        dengioo-utils)
set_property(TARGET testdengioo-util-logging PROPERTY C_STANDARD 99)

#confserialize
add_executable(testdengioo-util-confserialize
        util-confserialize.c
    )
target_link_libraries(testdengioo-util-confserialize
        dengioo-utils)
set_property(TARGET testdengioo-util-confserialize PROPERTY C_STANDARD 99)


#filesystem
add_executable(testdengioo-util-filesys
        util-filesys.c
    )
target_link_libraries(testdengioo-util-filesys
        dengioo-utils)
set_property(TARGET testdengioo-util-filesys PROPERTY C_STANDARD 99)


#os specifics
add_executable(testdengioo-util-os
        util-os.c
    )
target_link_libraries(testdengioo-util-os
        dengioo-utils)
set_property(TARGET testdengioo-util-os PROPERTY C_STANDARD 99)

#rng util
add_executable(testdengioo-util-rng
        util-rng.c
    )
target_link_libraries(testdengioo-util-rng
        dengioo-utils)
set_property(TARGET testdengioo-util-rng PROPERTY C_STANDARD 99)

#timer util
add_executable(testdengioo-util-timer
        util-timer.c
    )
target_link_libraries(testdengioo-util-timer
        dengioo-utils)
set_property(TARGET testdengioo-util-timer PROPERTY C_STANDARD 99)

#str util
add_executable(testdengioo-util-str
        util-str.c
    )
target_link_libraries(testdengioo-util-str
        dengioo-utils)
set_property(TARGET testdengioo-util-str PROPERTY C_STANDARD 99)

#vtor util
add_executable(testdengioo-util-vtor
        util-vtor.c
    )
target_link_libraries(testdengioo-util-vtor
        dengioo-utils)
set_property(TARGET testdengioo-util-vtor PROPERTY C_STANDARD 99)

#read zip files
add_executable(testdengioo-util-zipread util-zipread.c)
target_link_libraries(testdengioo-util-zipread dengioo-utils)
set_property(TARGET testdengioo-util-zipread PROPERTY C_STANDARD 99)

#threading util
add_executable(testdengioo-util-thread util-thread.c)
target_link_libraries(testdengioo-util-thread dengioo-utils)
set_property(TARGET testdengioo-util-thread PROPERTY C_STANDARD 99)
