#include <string.h>
#include <stdlib.h>

#include <cglm/cglm.h>

#include <dengioo/window.h>
#include <dengioo/input.h>
#include <dengioo/loadgl.h>
#include <dengioo/camera.h>
#include <dengioo/primitive.h>
#include <dengioo/draw.h>
#include <dengioo/lighting.h>
#include <dengioo/material.h>
#include <dengioo/viewport.h>

#include <dengioo-utils/filesys.h>
#include <dengioo-utils/logging.h>
#include <dengioo-utils/os.h>
#include <dengioo-utils/rng.h>
#include <dengioo-utils/debug.h>

#include <dengioo-gui/gui.h>

int main(int argc, char *argv[])
{
    int camscl = 0;

    for(int i = 0; i < argc; i++)
    {
        char* arg = argv[i];
        char* v = argv[i + 1];
        if(arg && v && strstr("-camscl", arg))
        {
            camscl = strtod(v, NULL);
        }
    }


    dengiooutils_debug_init();

    DengiooWindow* window;
    dengioo_window_init();
    window = dengioo_window_create(1280, 720, "testdengioo-camera-foward", NULL);
    dengioo_window_makecurrent(window);
    dengioo_window_loadgl(window);
    dengiooutils_filesys_init();

    const int prtbf_sz=1024;
    char* prtbf=malloc(prtbf_sz);

    dengioogui_init();
    float fontsz=24.0f;
    dengioogui_set_font(NULL,fontsz,512);

    dengiooutils_rng_set_seedwithtime();

    Shader stdshader;
    dengioo_shader_make_standard(DENGIOO_SHADER_STANDARD, &stdshader);

    Camera camera;
    dengioo_camera_setup(&camera);
    dengioo_camera_set_rendermode(DENGIOO_CAMERA_RENDER_FOWARD, &camera);

    if(camscl)
    {
        int max;
        glGetIntegerv(GL_MAX_TEXTURE_SIZE, &max);
        if(camscl * 16 > max)
        {
            dengiooutils_logging_log("WARNING::you passed a scale your GPU cannot possibly handle. Try passing %d you madlad!", max / 16);
        }

        dengioo_camera_resize(&camera, 16 * camscl, 9 * camscl);
        dengiooutils_logging_log("INFO::scaled to %dx%d", camera.render_width, camera.render_height);
    }else
    {
        dengiooutils_logging_log("pass a scaler 1 - 100 to scale camera aspect ratio with -camscl <scaler>");
    }

    dengioo_camera_apply(&stdshader, &camera);

    Material cube_mat;
    dengioo_material_setup(&cube_mat);
    dengioo_material_set_shader_color(&stdshader, &cube_mat);

    Primitive cube;
    dengioo_primitive_gen_cube(&cube, &stdshader);

    mat4 model;
    vec3 pos;

    DirLight dLight;
    memset(&dLight, 0, sizeof(DirLight));
    dengioo_lighting_setup_dirlight(&dLight);

    PointLight pLight;
    memset(&pLight, 0, sizeof(PointLight));
    dengioo_lighting_setup_pointlight(&pLight);

    pLight.position[1] = 5.5;
    pLight.light.diffuse[2] = 0;
    pLight.light.specular[2] = 0;

    dengioo_lighting_apply_dirlight(&dLight, &stdshader);
    dengioo_lighting_apply_pointlight(&pLight,&stdshader);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    while (dengioo_window_isrunning(window)) {

        glClearColor(.3, .2, .1, 1.0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        dengioogui_panel(0,0,1280/2,720/2, &camera.framebuffer.color[0], NULL, NULL);
        if(dengioogui_button(0,360,200,50,"Dump to fb.jpg",NULL))
        {
            dengioo_framebuffer_bind(GL_FRAMEBUFFER,&camera.framebuffer);
            Texture readback;
            dengioo_texture_make_canreadback_color(camera.render_width, camera.render_height, &readback);
            dengioo_framebuffer_readback(&readback, &camera.framebuffer);
            dengioo_texture_writeout("fb.jpg", 1, &readback);

            dengioo_texture_free_data(&readback);
            snprintf(prtbf,prtbf_sz,"dumped to %s/fb.jpg",dengiooutils_os_get_cwd());
            dengiooutils_os_dialog_messagebox("dump success",prtbf,0);

            dengioo_framebuffer_bind(GL_FRAMEBUFFER,NULL);
        }

        if(dengioogui_button(205,360,200,50,"render",NULL))
        {
            int w, h;
            dengioo_viewport_get(NULL, NULL, &w, &h);

            dengioo_camera_use(&camera);
            dengioo_viewport_set(0, 0, camera.render_width, camera.render_height);

            dengioo_material_use(&cube_mat);

            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    glm_vec3_zero(pos);
                    glm_mat4_identity(model);

                    pos[0] = (float)i+(float)i*(float)j;
                    pos[1] = (float)dengiooutils_rng_int(10)/8.5;
                    pos[2] = (float)j+(float)i*(float)j;

                    glm_translate(model, pos);
                    dengioo_shader_set_mat4(&stdshader, "model", model[0]);

                    dengioo_draw_primitive(&cube, &stdshader);
                }
            }

            dengioo_material_use(NULL);
            dengioo_camera_use(NULL);

            dengioo_viewport_set(0, 0, w, h);
        }

        dengioo_window_poll(window);
        dengioo_window_swapbuffers(window);
    }

    free(prtbf);
    dengioo_shader_destroy(&stdshader);

    dengioo_material_destroy(&cube_mat);

    dengioogui_terminate();

    dengiooutils_filesys_terminate();

    dengioo_window_destroy(window);
    dengioo_window_terminate();
    dengiooutils_debug_terminate();

    return 0;
}

