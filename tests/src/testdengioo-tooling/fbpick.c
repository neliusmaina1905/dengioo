#include <dengioo/window.h> //window_init, create
#include <dengioo/loadgl.h> //gl
#include <dengioo/shader.h> //shader
#include <dengioo-utils/logging.h>//log
#include <dengioo/primitive.h> //gen_plane
#include <dengioo/draw.h> //draw_prim
#include <dengioo/camera.h> //camera
#include <string.h> //memset, memcpy
#include <cglm/cglm.h>      //mat4

#include <dengioo/input.h> //mousepos
#include <dengioo-gui/gui.h>//text
#include <dengioo-utils/filesys.h> //f2m
#include <dengioo-utils/os.h> //filedialog

#include <stdlib.h> //free
#include <stdio.h> //snprintf
#include <math.h> //round
int main(int argc, char** argv)
{
    DengiooWindow* window;
    if(!dengioo_window_init() || !(window=dengioo_window_create(1280, 720, "testdengioo-tool-fbpick",NULL)))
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

    dengiooutils_filesys_init();

    Shader shader;
    shader.vertex_code =
            "attribute vec2 aPos;"
            "uniform mat4 projection;"
            "uniform mat4 model;"
            "void main()"
            "{"
                "gl_Position =  projection * model * vec4(aPos, 0.0, 1.0);"
            "}";
    shader.fragment_code =
            "uniform float red;"
            "void main()"
            "{"
                "gl_FragColor = vec4(red, 0.0, 0.0, 1.0);"
            "}";
    dengioo_shader_create(&shader);
    dengioo_shader_setup(&shader);


    Primitive quad;
    dengioo_primitive_gen_quad(&quad, &shader);

    mat4 proj, model;
    glm_ortho(0.0, w, 0.0, h, -1.0, 1.0, proj);
    dengioo_shader_set_mat4(&shader, "projection", proj[0]);
    float scl = 25.0f;
    vec3 pos, scale = {scl, scl, scl};

    dengioogui_init();

    char* fontfile = dengiooutils_os_dialog_fileopen("Open a .tff or .otf font file...");
    if(!fontfile)
    {
        dengiooutils_logging_log("ERROR::Please pick a font!");
        return 1;
    }

    File2Mem ttf;
    ttf.file = fontfile;
    dengiooutils_filesys_file2mem_load(&ttf);
    free(fontfile);
    float fontsz = 32.0f;
    if(!dengioogui_set_font(ttf.mem, fontsz, 512))
    {
        dengiooutils_logging_log("ERROR::cannot load that font!");
        return 1;
    }

    char txtbuf[150];

    float space = 0.3f;

    while(dengioo_window_isrunning(window))
    {
        glClearColor(0.0, 0.0, 0.0, 0.0); //zero out to avoid color mixup
        glClear(GL_COLOR_BUFFER_BIT);

        dengioo_draw_primitive(&quad, &shader);

        uint32_t ids = 20;
        for(uint32_t i = 0; i < ids; i++)
        {
            glm_mat4_identity(model);
            pos[0] = (float)(2.0 + space) * i * scl + scl, pos[1] = scl, pos[2] = 0.0;
            glm_translate(model, pos);
            glm_scale(model, scale);
            float red = (float)(i + 1) / (float)ids;
            dengioo_shader_set_float(&shader, "red", red);
            dengioo_shader_set_mat4(&shader, "model", model[0]);

            dengioo_draw_primitive(&quad, &shader);

            snprintf(txtbuf, sizeof(txtbuf), "%d", i + 1);
            dengioogui_text((2.0 + space) * i * scl + (scl / 2), scl + fontsz , txtbuf, NULL);
        }

        double mx = dengioo_input_get_mousepos_x();
        double my = dengioo_input_get_mousepos_y();
        uint32_t px = 0;
        glFinish();
        glReadPixels((int)mx, (int)my, 1, 1, GL_RED, GL_UNSIGNED_INT, &px);
        double id_raw = ((double)px / (double)UINT32_MAX) * (double)ids;
        uint32_t id_rnd = round(id_raw);

        snprintf(txtbuf, sizeof(txtbuf), "px(red = uint32_t) : %u, hovering on : %u", px, id_rnd);
        dengioogui_text(0.0, scl + (2 * fontsz) , txtbuf, NULL);

        dengioogui_text(0.0, scl + (3 * fontsz), "This is just a demo reading window framebuffer. In an actual situation, a sole MRT framebuffer is used", NULL);

        dengioo_window_swapbuffers(window);
        dengioo_window_poll(window);
    }
    dengioogui_terminate();
    dengiooutils_filesys_terminate();

    dengiooutils_filesys_file2mem_free(&ttf);
    dengioo_window_destroy(window);
    dengioo_window_terminate();
    return 0;
}
