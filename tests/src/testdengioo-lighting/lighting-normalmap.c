#include <dengioo/dengioo.h>

#include <string.h> //memset
#ifdef DENGIOO_ANDROID
#define SWBTNS
#endif
#define SWBTNS
int testdengioo_lighting_normalmap(int argc, char **argv)
{
    const char* GL = (const char*)glGetString(GL_VERSION);

    const size_t prtbuf_sz = 1024;
    char* prtbuf = malloc(prtbuf_sz);

    Shader stdshdr,dftshdr ;
    dengioo_shader_make_standard(DENGIOO_SHADER_STANDARD, &stdshdr);
    dengioo_shader_make_standard(DENGIOO_SHADER_DEFAULT, &dftshdr);

    Material plane_mat;
    dengioo_material_setup(&plane_mat);
    dengioo_material_set_shader_color(&stdshdr, &plane_mat);

    File2Mem f2m;
    Texture diffuseTex;
    memset(&diffuseTex, 0, sizeof(Texture));
    diffuseTex.interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;
    diffuseTex.auto_dataonload = 1;
    const char* brickfile = "textures/2d/brickwall.jpg";
    dengioo_load_asset(brickfile, &f2m.mem, &f2m.size);
    dengioo_texture_load_mem(f2m.mem, f2m.size, 1, &diffuseTex);
    free(f2m.mem);

    Texture normalTex;
    memset(&normalTex, 0, sizeof(Texture));
    normalTex.interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;
    normalTex.auto_dataonload = 1;
    const char* brickfile_n = "textures/2d/brickwall_normal.jpg";
    dengioo_load_asset(brickfile_n, &f2m.mem, &f2m.size);
    dengioo_texture_load_mem(f2m.mem, f2m.size, 1, &normalTex);
    free(f2m.mem);

    dengioo_material_set_texture(&diffuseTex, "diffuseTex", &plane_mat);
    dengioo_material_set_texture(&normalTex, "normalTex", &plane_mat);

    Primitive axis;
    dengioo_primitive_gen_axis(&axis, &dftshdr);

    Primitive plane, cube;
    dengioo_primitive_gen_plane(&plane, &stdshdr);
    dengioo_primitive_gen_cube(&cube, &stdshdr);

    PointLight pLight;
    memset(&pLight, 0, sizeof(PointLight));
    dengioo_lighting_setup_pointlight(&pLight);

    pLight.position[0] = 0.5f;
    pLight.position[1] = 2.5f;
    pLight.position[2] = 1.5f;

    pLight.light.strength = 2.0f;

    Camera camera;
    dengioo_camera_setup(&camera);
    dengioo_camera_apply(&stdshdr, &camera);
    dengioo_camera_apply(&dftshdr, &camera);

    mat4 model;
    vec3 scale = {5.0f, 5.0f, 5.0f};
    vec3 position = {0.0f, 1.0f, 0.0f};
    vec4 yellow = {1.0f, 1.0f, 0.0f, 1.0f};

    char fps[100];
    snprintf(fps, sizeof(fps), "FPS : 0.0 (0.0ms)");
    double elapsed = 0;
    float fontsz = dengioogui_get_fontsz();

    glLineWidth(3.0f);

#ifdef SWBTNS
    Texture joy, joyhand;
    float red[4] = {1.0, 0.0, 0.0, 1.0};
    float green[4] = {0.0, 1.0, 0.0, 1.0};
    Texture* texptr[2] = {&joy, &joyhand};
    static const char* joytexstrs[] =
    {
        "textures/2d/clamp.png",
        "textures/2d/handle.png",
    };
    memset(&joy, 0, sizeof(joy));
    memset(&joyhand, 0, sizeof(joyhand));
    joy.auto_dataonload = 1;
    joyhand.auto_dataonload = 1;
    joy.interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;
    joyhand.interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;
    for(int i = 0; i < 2; i++)
    {
        dengioo_load_asset(joytexstrs[i], &f2m.mem, &f2m.size);
        dengioo_texture_load_mem(f2m.mem, f2m.size, 1, &normalTex);
        dengioo_texture_load_mem(f2m.mem, f2m.size, 1, texptr[i]);
        free(f2m.mem);
    }
#endif

    /*TODO: before we actually get a working lighting system,
     * we set number of lights manually */
    dengioo_shader_set_int(&stdshdr, "nr_pointLights", 1);
    
    SWInput_Joystick store;
    memset(&store, 0, sizeof(store));
    while(dengioo_update())
    {
        dengioo_material_use(&plane_mat);

        glm_mat4_identity(model);
        glm_scale(model, scale);
        dengioo_shader_set_mat4(&stdshdr, "model", model[0]);
        dengioo_draw_primitive(&plane, &stdshdr);

        glm_mat4_identity(model);
        glm_translate(model, position);
        dengioo_shader_set_mat4(&stdshdr, "model", model[0]);
        dengioo_draw_primitive(&cube, &stdshdr);

        double delta = dengiooutils_timer_get_delta() / 1000.0;
        elapsed += delta;
        if(elapsed > 1.0)
        {
            snprintf(fps, sizeof(fps), "FPS : %.1f (%.1fms)", 1 / delta, delta * 1000);
            elapsed = 0;
        }
        static const float speed = 6.0f;

        dengioo_lighting_apply_pointlight(&pLight, &stdshdr);

        if(dengioo_input_get_key('W') || dengioo_input_gamepad_get_btn(DENGIOO_INPUT_PAD0, DENGIOO_INPUT_PAD_BUTTON_DPAD_UP))
            pLight.position[2] -= delta * speed;

        if(dengioo_input_get_key('S') || dengioo_input_gamepad_get_btn(DENGIOO_INPUT_PAD0, DENGIOO_INPUT_PAD_BUTTON_DPAD_DOWN))
            pLight.position[2] += delta * speed;

        if(dengioo_input_get_key('A') || dengioo_input_gamepad_get_btn(DENGIOO_INPUT_PAD0, DENGIOO_INPUT_PAD_BUTTON_DPAD_LEFT))
            pLight.position[0] -= delta * speed;

        if(dengioo_input_get_key('D') || dengioo_input_gamepad_get_btn(DENGIOO_INPUT_PAD0, DENGIOO_INPUT_PAD_BUTTON_DPAD_RIGHT))
            pLight.position[0] += delta * speed;

        if(dengioo_input_get_key('E') || dengioo_input_gamepad_get_btn(DENGIOO_INPUT_PAD0, DENGIOO_INPUT_PAD_BUTTON_A))
            pLight.position[1] += delta * speed;

        if(dengioo_input_get_key('C') || dengioo_input_gamepad_get_btn(DENGIOO_INPUT_PAD0, DENGIOO_INPUT_PAD_BUTTON_X))
            pLight.position[1] -= delta * speed;

        glm_mat4_identity(model);
        glm_translate(model, pLight.position);
        dengioo_shader_set_mat4(&dftshdr, "model", model[0]);
        float axiscol[3];
        for (int i = 0; i < 3; i++) {
            memset(axiscol, 0, sizeof(axiscol));
            axiscol[i] = 1.0f;
            axis.index_count = 2;
            axis.offset = (void*)(i*2*sizeof (uint16_t));
            dengioo_shader_set_vec3(&dftshdr, "color", axiscol);
            dengioo_draw_primitive(&axis, &dftshdr);
        }
        
#ifdef SWBTNS
        int w, h;

        dengioo_viewport_get(NULL, NULL, &w, &h);
        float joydim = 300.0f; // w, h
        float joyoff = 100.0f;
        vec2 input = {0.0f, 0.0f};

        dengioo_input_swinput_joystick(w - joyoff - joydim , joyoff,
                joydim, joydim,
                &joy, red, &joyhand, green, 
                &input[0], &input[1],
                &store);
        
        dengioogui_set_button_repeatable(1);
        if(dengioogui_button(joyoff, joyoff + joydim / 2.0f, joydim / 2.0f, joydim / 2.0f, "E", NULL))
            pLight.position[1] += delta * speed;
        if(dengioogui_button(joyoff, joyoff, joydim / 2.0f, joydim / 2.0f, "C", NULL))
            pLight.position[1] -= delta * speed;
        
        dengioogui_set_button_repeatable(0);
        pLight.position[2] -= (delta * speed * input[1]);
        pLight.position[0] += (delta * speed * input[0]);
#endif

        dengioogui_text(10, 10, GL, NULL);

        dengioogui_text(10, 10 + fontsz, fps, yellow);

        dengioogui_text(10, 10 + 3 * fontsz, "WASD(DPAD,JOYSTICK) = MOVE LIGHT, EC(A,X) = UP/DOWN", NULL);

        snprintf(prtbuf, prtbuf_sz, "pLight.position: %.3f, %.3f, %.3f ", pLight.position[0], pLight.position[1], pLight.position[2]);

        dengioogui_text(10, 10 + 4 * fontsz, prtbuf, NULL);
    }
    free(prtbuf);
    dengioo_material_destroy(&plane_mat);

    return 0;
}

#ifndef DENGIOO_ANDROID
int main(int argc, char** argv)
{
    DengiooInitOpts* opts = dengioo_init_get_opts();
    opts->window_title = "testdengioo-lighting-normalmap";
    dengioo_init();
    testdengioo_lighting_normalmap(argc, argv);
    dengioo_terminate();
}
#endif
