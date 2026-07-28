set(dengioo-core-src
src/window.c
src/shader.c
src/buffer.c
src/checkgl.c
src/vertex.c
src/texture.c
src/camera.c
src/primitive.c
src/input.c
src/draw.c
src/framebuffer.c
src/material.c
src/lighting.c
src/vao.c
src/renderbuffer.c
src/stb_image.c
src/stb_image_write.c
src/viewport.c
${PROJECT_SOURCE_DIR}/deps/glad/src/glad.c
#src/dgl.c
src/entrygl.c
)

set(dengioo-core-hdr
#${PROJECT_BINARY_DIR}/dengioo_config.h
include/dengioo/window.h
include/dengioo/loadgl.h
include/dengioo/checkgl.h
include/dengioo/buffer.h
include/dengioo/vertex.h
include/dengioo/shader.h
include/dengioo/texture.h
include/dengioo/camera.h
include/dengioo/primitive.h
include/dengioo/input.h
include/dengioo/draw.h
include/dengioo/framebuffer.h
include/dengioo/material.h
include/dengioo/lighting.h
include/dengioo/vao.h
include/dengioo/renderbuffer.h
include/dengioo/viewport.h
include/dengioo/entrygl.h
include/dengioo/dgl.h
)

configure_file(
    src/shaders/standard.frag.glsl.in
    standard.frag.glsl
)

# resource list
set(coreres
    lib/dengioo-core/src/shaders/debug-normals.frag.glsl
    lib/dengioo-core/src/shaders/debug-normals.vert.glsl
    lib/dengioo-core/src/shaders/default.frag.glsl
    lib/dengioo-core/src/shaders/default.vert.glsl
    lib/dengioo-core/src/shaders/gui_text.frag.glsl
    lib/dengioo-core/src/shaders/gui_panel.frag.glsl
    lib/dengioo-core/src/shaders/gui.vert.glsl
    lib/dengioo-core/src/shaders/shadow2d.vert.glsl
    lib/dengioo-core/src/shaders/shadow2d.frag.glsl
    lib/dengioo-core/src/shaders/shadow3d.vert.glsl
    lib/dengioo-core/src/shaders/shadow3d.frag.glsl
    lib/dengioo-core/src/shaders/shadow3d.geom.glsl
    lib/dengioo-core/src/shaders/shadow3d_es.vert.glsl
    lib/dengioo-core/src/shaders/shadow3d_es.frag.glsl
    lib/dengioo-core/src/shaders/shadow3d_es.geom.glsl
    lib/dengioo-core/src/shaders/skybox.vert.glsl
    lib/dengioo-core/src/shaders/skybox2d.frag.glsl
    lib/dengioo-core/src/shaders/skyboxcube.frag.glsl
    lib/dengioo-core/src/shaders/standard.vert.glsl
    lib/dengioo-core/src/shaders/discard.frag.glsl
    LICENSE.md
)

set(coreres_generated
    standard.frag.glsl
)

# compile
foreach(res ${coreres})
    set(inresname ${dengioo_SOURCE_DIR}/${res})
    get_filename_component(barename ${res} NAME)
    set(outresname ${CMAKE_CURRENT_BINARY_DIR}/${barename}-res.c)
    add_custom_command(
        OUTPUT ${outresname}
        COMMAND dengioo-rc -enb ${inresname} ${outresname}
        DEPENDS ${inresname}
        VERBATIM
    )
# append
    list(APPEND dengioo-core-src ${outresname})
endforeach()
# compile
foreach(res ${coreres_generated})
    set(inresname ${CMAKE_CURRENT_BINARY_DIR}/${res})
    get_filename_component(barename ${res} NAME)
    set(outresname ${CMAKE_CURRENT_BINARY_DIR}/${barename}-res.c)
    add_custom_command(
        OUTPUT ${outresname}
        COMMAND dengioo-rc -enb ${inresname} ${outresname}
        DEPENDS ${inresname}
        VERBATIM
    )
# append
    list(APPEND dengioo-core-src ${outresname})
endforeach()

if(DENGIOO_HAS_WAYLAND_CLIENT)
    #generate wl resources
    set(wl-prots
        stable/xdg-shell/xdg-shell.xml
        unstable/xdg-decoration/xdg-decoration-unstable-v1.xml
    )
    foreach(prot ${wl-prots})
        set(in ${wayland_protocols_pkgdatadir}/${prot})
        get_filename_component(barename ${prot} NAME)
        set(outsrc ${CMAKE_CURRENT_BINARY_DIR}/${barename}.c)
        set(outhdr ${CMAKE_CURRENT_BINARY_DIR}/${barename}.h)
        add_custom_command(
            OUTPUT ${outsrc}
            COMMAND ${wayland_scanner} private-code ${in} ${outsrc}
            DEPENDS ${in}
            VERBATIM
        )
        add_custom_command(
            OUTPUT ${outhdr}
            COMMAND ${wayland_scanner} client-header ${in} ${outhdr}
            DEPENDS ${in}
            VERBATIM
        )
        list(APPEND dengioo-core-src ${outsrc} ${outhdr})
    endforeach()
endif()

set(dengioo-core-incl)
if(DENGIOO_HAS_WAYLAND_CLIENT)
    #wl_protos.xml.h
    list(APPEND dengioo-core-incl ${CMAKE_CURRENT_BINARY_DIR})
endif()
set(dengioo-core-link dengioo-utils)

if(DENGIOO_HAS_X11)
    list(APPEND dengioo-core-link ${x11_LIBRARIES})
endif()

if(DENGIOO_HAS_EGL)
    list(APPEND dengioo-core-link ${DENGIOO_HAS_EGL})
endif()

IF(DENGIOO_HAS_GLX)
    list(APPEND dengioo-core-link ${glx_LIBRARIES})
endif()

if(DENGIOO_HAS_WAYLAND_CLIENT)
    list(APPEND dengioo-core-link
        ${wayland_client_LIBRARIES}
        ${wayland_egl_LIBRARIES}
        ${xkbcommon_LIBRARIES}
    )
endif()

if(UNIX)
    list(APPEND dengioo-core-link m)
endif()

# xinput = basic vibration, opengl32 = wgl
if(WIN32)
    list(APPEND dengioo-core-link xinput opengl32)
endif()

#ANativeWindow_
if(ANDROID_NDK)
    list(APPEND dengioo-core-link android)
endif()

dengioo_add_lib(dengioo-core "Core")
