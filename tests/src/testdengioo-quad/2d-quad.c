#include <dengioo/window.h> //window_init, create
#include <dengioo/loadgl.h> //gl
#include <dengioo/shader.h> //shader
#include <dengioo/primitive.h>//prim
#include <dengioo/draw.h> //draw_prim
#include <dengioo-utils/logging.h>//log

Primitive quad;
Shader shader;

int main(int argc, char** argv)
{
    DengiooWindow* window;
    if(!dengioo_window_init() || !(window=dengioo_window_create(1280, 720, "testdengioo-2d-quad",NULL)))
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

    shader.vertex_code =
            "attribute vec3 aPos;"
            "void main()"
            "{"
                "gl_Position = vec4(aPos, 1.0);"
            "}";
    shader.fragment_code =
            "void main()"
            "{"
                "gl_FragColor = vec4(1.0, 0.0, 1.0, 1.0);"
            "}";
    dengioo_shader_create(&shader);
    dengioo_shader_setup(&shader);

    dengioo_primitive_gen_quad(&quad, &shader);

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
