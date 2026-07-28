if(DENGIOO_SCRIPTING_PYTHON)
    add_executable(testdengioo-script-python script-python.c)
    target_link_libraries(testdengioo-script-python ${dengioo} dengioo_glue_lib)
    set_property(TARGET testdengioo-script-python PROPERTY C_STANDARD 99)
endif()

add_executable(testdengioo-script-nsl script-nsl.c)
target_link_libraries(testdengioo-script-nsl ${dengioo} dengioo_glue_lib)
set_property(TARGET testdengioo-script-nsl PROPERTY C_STANDARD 99)

if(DENGIOO_HAS_BULLET)
    add_executable(testdengioo-script-nslbullet script-nslbullet.c)
    target_link_libraries(testdengioo-script-nslbullet ${dengioo})
    set_property(TARGET testdengioo-script-nslbullet PROPERTY C_STANDARD 99)

    add_executable(testdengioo-script-nslbullet-car script-nslbullet-car.c )
    target_link_libraries(testdengioo-script-nslbullet-car ${dengioo} dengioo_glue_lib)
    set_property(TARGET testdengioo-script-nslbullet-car PROPERTY C_STANDARD 99)

endif()

if(DENGIOO_HAS_LIBPULSE_SIMPLE)
    add_executable(testdengioo-script-nslpulseaudio script-nslpulseaudio.c)
    target_link_libraries(testdengioo-script-nslpulseaudio ${dengioo} dengioo_glue_lib)
    set_property(TARGET testdengioo-script-nslpulseaudio PROPERTY C_STANDARD 99)
endif()
