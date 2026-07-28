#include <dengioo/window.h> //window_init, create
#include <dengioo/loadgl.h> //gl
#include <dengioo/shader.h> //shader
#include <dengioo-utils/logging.h>//log
#include <dengioo/texture.h>//
#include <dengioo/primitive.h>//prim
#include <dengioo/draw.h> //draw_prim
#include <string.h> //memset

#include <dengioo-utils/os.h>//dialogopen
#include <stdlib.h> //free
int main(int argc, char** argv)
{
    DengiooWindow* window;
    if(!dengioo_window_init() || !(window=dengioo_window_create(1280, 720, "testdengioo-2d-quadtextured",NULL)))
    {
        dengiooutils_logging_log("ERROR::cannot create window\n");
        return 1;
    }
    dengioo_window_makecurrent(window);
    if(!dengioo_window_loadgl(window))
    {
        dengiooutils_logging_log("ERROR::cannot load gl!\n");
        return 1;
    }

    int w, h;
    dengioo_window_get_dim(window, &w, &h);
    dengiooutils_logging_log("INFO::init window %dx%d\n", w, h);

    dengiooutils_logging_log("INFO::GL : %s\n", glGetString(GL_VERSION));
    Shader shader;
    shader.vertex_code =
            "attribute vec3 aPos;"
            "attribute vec2 aTexCoord;"
            "varying vec2 TexCoord;"
            "void main()"
            "{"
                "gl_Position = vec4(aPos, 1.0);"
                "TexCoord = aTexCoord;"
            "}";
    shader.fragment_code =
            "uniform sampler2D texture;"
            "varying vec2 TexCoord;"
            "void main()"
            "{"
                "gl_FragColor = texture2D(texture, TexCoord);"
            "}";
    dengioo_shader_create(&shader);
    dengioo_shader_setup(&shader);

    Primitive quad;
    dengioo_primitive_gen_quad(&quad, &shader);

    Texture texture;
    memset(&texture, 0, sizeof(Texture));
    texture.interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;
    char* tex_file = dengiooutils_os_dialog_fileopen("Select a 3 or 4 channel png or jpg");
    dengioo_texture_load_file(tex_file, 1, &texture);
    free(tex_file);
    uint32_t fmt = texture.channels == 3 ? GL_RGB : GL_RGBA;
    texture.internal_format = fmt;
    texture.format = fmt;
    texture.type = GL_UNSIGNED_BYTE;
    texture.filter_min=GL_LINEAR;

    //resize to texture size
    if(texture.width > 0)
        dengioo_window_resize(window, texture.width, texture.height);

    dengioo_texture_gen(1, &texture);
    dengioo_texture_bind(GL_TEXTURE_2D, &texture);

    dengioo_texture_data(GL_TEXTURE_2D, &texture);
    dengioo_texture_set_params(GL_TEXTURE_2D, &texture);
    dengioo_texture_free_data(&texture);

    while(dengioo_window_isrunning(window))
    {
        glClearColor(1.0, 0.5, 0.3, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);

        dengioo_draw_primitive(&quad, &shader);

        dengioo_window_swapbuffers(window);
        dengioo_window_poll(window);
    }

    dengioo_window_destroy(window);
    dengioo_window_terminate();
    return 0;
}

//could use this as a DIY image viewer haha...
