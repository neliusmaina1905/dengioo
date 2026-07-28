set(dengioo-gui-src
src/gui.c
)

set(dengioo-gui-hdr
include/dengioo-gui/gui.h
include/dengioo-gui/embfonts.h
)

set(dengioo-gui-embfonts-src)

# OPEN SANS
if(DENGIOO_FONT_EMBED_OPENSANS_REGULAR)
    list(APPEND dengioo-gui-embfonts-src src/embfonts/opensans/OpenSans-Regular.ttf)
endif()
if(DENGIOO_FONT_EMBED_OPENSANS_ITALIC)
    list(APPEND dengioo-gui-embfonts-src src/embfonts/opensans/OpenSans-Italic.ttf)
endif()
list(APPEND dengioo-gui-embfonts-src src/embfonts/opensans/OpenSans-Light.ttf)

#SOURCE SANS PRO
if(DENGIOO_FONT_EMBED_SOURCESANSPRO_REGULAR)
    list(APPEND dengioo-gui-embfonts-src src/embfonts/sourcesanspro/SourceSansPro-Regular.ttf)
endif()

if(DENGIOO_FONT_EMBED_SOURCESANSPRO_ITALIC)
    list(APPEND dengioo-gui-embfonts-src src/embfonts/sourcesanspro/SourceSansPro-Italic.ttf)
endif()

if(DENGIOO_FONT_EMBED_SOURCESANSPRO_LIGHT)
    list(APPEND dengioo-gui-embfonts-src src/embfonts/sourcesanspro/SourceSansPro-Light.ttf)
endif()

# ROBOTO
if(DENGIOO_FONT_EMBED_ROBOTO_REGULAR)
    list(APPEND dengioo-gui-embfonts-src src/embfonts/roboto/Roboto-Regular.ttf)
endif()

if(DENGIOO_FONT_EMBED_ROBOTO_ITALIC)
    list(APPEND dengioo-gui-embfonts-src src/embfonts/roboto/Roboto-Italic.ttf)
endif()

if(DENGIOO_FONT_EMBED_ROBOTO_LIGHT)
    list(APPEND dengioo-gui-embfonts-src src/embfonts/roboto/Roboto-Light.ttf)
endif()

# compile
foreach(res ${dengioo-gui-embfonts-src})
# inres and outres should be absolute paths for fair measure
    set(inresname ${CMAKE_CURRENT_SOURCE_DIR}/${res})
    get_filename_component(barename ${res} NAME)
    set(outresname ${CMAKE_CURRENT_BINARY_DIR}/${barename}-res.c)
    add_custom_command(
        OUTPUT ${outresname}
        COMMAND dengioo-rc ${inresname} ${outresname}
        DEPENDS ${inresname}
        VERBATIM
    )

# append
    list(APPEND dengioo-gui-src ${outresname})
endforeach()

set(dengioo-gui-link dengioo-core dengioo-utils)

if(fontconfig_LIBRARIES AND UNIX)
    list(APPEND dengioo-gui-link ${fontconfig_LIBRARIES})
endif()

dengioo_add_lib(dengioo-gui "Native GUI")
