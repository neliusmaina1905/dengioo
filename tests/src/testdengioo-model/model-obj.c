#include <dengioo/window.h> //window_init, create
#include <dengioo/loadgl.h> //gl
#include <dengioo/shader.h> //shader
#include <dengioo-utils/logging.h>//log
#include <dengioo/primitive.h> //gen_plane
#include <dengioo/draw.h> //draw_prim
#include <dengioo/camera.h> //camera
#include <dengioo/input.h> //pollevents
#include <string.h> //memset, memcpy
#include <cglm/cglm.h>      //mat4

#include <dengioo-model/model.h> //loadobj
#include <dengioo-utils/os.h> //filedialog
#include <stdlib.h> //free
int main(int argc, char** argv)
{
    DengiooWindow* window;
    if(!dengioo_window_init() || !(window=dengioo_window_create(1280, 720, "testdengioo-modelobj", NULL)))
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
            "attribute vec3 aNormal;"
            "uniform mat4 projection;"
            "uniform mat4 view;"
            "uniform mat4 model;"

            "varying vec3 Normal;"

            "void main()"
            "{"
                "gl_Position =  projection * view * model * vec4(aPos, 1.0);"
                "Normal = aNormal;"
            "}";
    shader.fragment_code =
            "precision mediump float;"
            "varying vec3 Normal;"
            "void main()"
            "{"
                "gl_FragColor = vec4(Normal, 1.0);"
            "}";
    dengioo_shader_create(&shader);
    dengioo_shader_setup(&shader);

    char* file = dengiooutils_os_dialog_fileopen("Select a wavefront .obj file");
    if (!file) {
        dengiooutils_logging_log("ERROR::No file selected!");
        return 1;
    }
    size_t meshes;
    Primitive* loaded = dengioomodel_load_file(DENGIOO_MODEL_FORMAT_OBJ, file, &meshes, &shader);
    free(file);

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
    dengioo_camera_apply(&shader, &camera);

    mat4 model;
    glm_mat4_identity(model);
    dengioo_shader_set_mat4(&shader, "model", model[0]);

    //"wirframe" mode
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    while(dengioo_window_isrunning(window))
    {
        glClearColor(0.1, 0.1, 0.1, 1.0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        for (size_t i=0; i<meshes; i++) {
            dengioo_draw_primitive(&loaded[i], &shader);
        }

        dengioo_window_swapbuffers(window);
        dengioo_window_poll(window);
    }

    free(loaded);

    dengioo_window_destroy(window);
    dengioo_window_terminate();
    return 0;
}
