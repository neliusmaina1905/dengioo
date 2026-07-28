#include <dengioo/dengioo.h>

void draw_axis(Primitive* axis, Shader* shader)
{
    float color[3];
    for (int i = 0; i < 3; i++) {
        color[0] = i == 0 ? 1.0f : 0.0f, color[1] = i == 1 ? 1.0f : 0.0f, color[2] = i == 2 ? 1.0f : 0.0f;
        axis->offset = (void*)(i*2*sizeof (uint16_t));
        dengioo_shader_set_vec3(shader, "color", color);
        dengioo_draw_primitive(axis, shader);
    }
}


int main(int argc, char *argv[])
{
    DengiooInitOpts* opts = dengioo_init_get_opts();
    opts->window_title = "testdengioo-cube-skyboxcube";
    dengioo_init();

    const size_t prtbf_sz = 2048;
    char* prtbf = malloc(prtbf_sz);

    Shader sky, dft;
    dengioo_shader_make_standard(DENGIOO_SHADER_SKYBOXCUBE, &sky);
    dengioo_shader_make_standard(DENGIOO_SHADER_DEFAULT, &dft);

    Primitive cube, axis;
    dengioo_primitive_gen_cube(&cube, &sky);
    dengioo_primitive_gen_axis(&axis, &dft);
    axis.index_count = 2;

    Material cubemap_mat;
    dengioo_material_setup(&cubemap_mat);
    dengioo_material_set_shader_color(&sky, &cubemap_mat);

    Camera camera;
    dengioo_camera_setup(&camera);

    Texture cubemap;
    memset(&cubemap, 0, sizeof(Texture));
    cubemap.type = GL_UNSIGNED_BYTE;
    cubemap.filter_min = GL_LINEAR;
    cubemap.interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;

    dengioo_texture_gen(1, &cubemap);
    dengioo_texture_bind(GL_TEXTURE_CUBE_MAP, &cubemap);
    for(int i = 0; i < 6; i++)
    {
        snprintf(prtbf, prtbf_sz, "%s/textures/cubemaps/sea/sea%d.jpg",
                 dengiooutils_filesys_get_assetsdir(),
                 i + 1);
        dengioo_texture_load_file(prtbf, 0, &cubemap);
        cubemap.format = cubemap.channels == 3 ? GL_RGB : GL_RGBA;
        cubemap.internal_format = cubemap.format;
        dengioo_texture_data(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, &cubemap);
        dengioo_texture_free_data(&cubemap);
    }
    dengioo_texture_set_params(GL_TEXTURE_CUBE_MAP, &cubemap);
    dengioo_texture_bind(GL_TEXTURE_CUBE_MAP, NULL);

    dengioo_material_set_texture(&cubemap, "cubemap", &cubemap_mat);

    //disable culling
    glDisable(GL_CULL_FACE);
    glLineWidth(4.0);

    mat4 model;
    while(dengioo_update())
    {
        double delta = dengiooutils_timer_get_delta() / 1000.0;
        double speed = 5;

        if(dengioo_input_get_key('A'))
            camera.position[0] -= speed * delta;

        if(dengioo_input_get_key('D'))
            camera.position[0] += speed * delta;

        if(dengioo_input_get_key('W'))
            camera.position[2] -= speed * delta;

        if(dengioo_input_get_key('S'))
            camera.position[2] += speed * delta;

        if(dengioo_input_get_key('E'))
            camera.position[1] += speed * delta;

        if(dengioo_input_get_key('C'))
            camera.position[1] -= speed * delta;

        dengioo_camera_lookat(NULL, &camera);
        dengioo_camera_apply(&sky, &camera);
        dengioo_camera_apply(&dft, &camera);

        //GEOMETRY
        glDepthFunc(GL_LESS);

        glm_mat4_identity(model);
        dengioo_shader_set_mat4(&dft, "model", model[0]);
        draw_axis(&axis, &dft);

        //&skyBOX
        glDepthFunc(GL_LEQUAL);

        dengioo_material_use(&cubemap_mat);

        dengioo_draw_primitive(&cube, &sky);

        dengioo_material_use(NULL);

        //GUI
        glDepthFunc(GL_LESS);

        dengioogui_text(10, 10, "USE WASD=move camera, EC = up/dowm", NULL);
    }

    dengioo_material_destroy(&cubemap_mat);

    free(prtbf);
    dengioo_terminate();
    return 0;
}
