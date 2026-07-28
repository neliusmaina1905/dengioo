#include <dengioo/window.h> //window_init, create
#include <dengioo/loadgl.h> //gl
#include <dengioo/shader.h> //shader
#include <dengioo-utils/logging.h>//log
#include <dengioo/primitive.h> //gen_plane
#include <dengioo/draw.h> //draw_prim
#include <dengioo/camera.h> //camera
#include <string.h> //memset, memcpy
#include <cglm/cglm.h>      //mat4

int main(int argc, char** argv)
{
    DengiooWindow* window = NULL;
    if(!dengioo_window_init() || !(window = dengioo_window_create(1280, 720, "testdengioo-3d-cube", NULL)))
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
            "uniform mat4 projection;"
            "uniform mat4 view;"
            "uniform mat4 model;"
            "void main()"
            "{"
                "gl_Position =  projection * view * model * vec4(aPos, 1.0);"
            "}";
    shader.fragment_code =
            "void main()"
            "{"
                "gl_FragColor = vec4(1.0, 0.0, 1.0, 1.0);"
            "}";
    dengioo_shader_create(&shader);
    dengioo_shader_setup(&shader);


    Primitive cube;
    dengioo_primitive_gen_cube(&cube, &shader);

    Camera camera;
    camera.near = 0.01f;
    camera.far = 100.0f;
    camera.fov = 60.0f;
    float position[] = {3.0f, 3.0f, 3.0f};
    float target[] = {0.0f, 0.0f, 0.0f};

    memcpy(camera.position, position, sizeof(position));

    //FIXME : Break on resize window framebuffer
    dengioo_camera_project_perspective((float)w / (float)h, &camera);
    dengioo_camera_lookat(target, &camera);

    mat4 model;
    glm_mat4_identity(model);

    dengioo_shader_set_mat4(&shader, "projection", camera.projection_mat);
    dengioo_shader_set_mat4(&shader, "view", camera.view_mat);
    dengioo_shader_set_mat4(&shader, "model", model[0]);

    //"wirframe" mode
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    while(dengioo_window_isrunning(window))
    {
        glClearColor(1.0, 0.5, 0.3, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);

        dengioo_draw_primitive(&cube, &shader);

        dengioo_window_swapbuffers(window);
        dengioo_window_poll(window);
    }
    dengioo_window_destroy(window);
    dengioo_window_terminate();
    return 0;
}
