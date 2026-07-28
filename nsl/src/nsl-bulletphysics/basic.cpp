#include "dengioobulletcommon.h"
typedef struct
{
    const char* str;
    float* val;
}ShadowProp;

btDynamicsWorld* worldref = NULL;
btRigidBody* cube_bodyref;
Scene* scene;
Material plane_mat, cube2_mat;
Entity* cube_ent;
Entity* dl_ent ;
DirLight* dl_ent_dl;
Entity* pl_ent;
Texture pl_ent_gizmo;
const size_t prtbf_sz = 2048;
char* prtbf;
Entity* cam_ent;
float black_f[4] = {0.0f, 0.0f, 0.0f, 1.0f};
NSL testnsl;
void basic_tickcb(btDynamicsWorld* world, float ts);

void basic_update()
{
    static const float force = 5.0f;
    if(dengioo_input_get_key('F'))
        cube_bodyref->applyCentralImpulse(btVector3(0, force, 0));
    if(dengioo_input_get_key('G'))
        cube_bodyref->applyCentralImpulse(btVector3(0, -force, 0));

    if(dengioo_input_get_key('W'))
        cube_bodyref->applyCentralImpulse(btVector3(0, 0, -force));
    if(dengioo_input_get_key('S'))
        cube_bodyref->applyCentralImpulse(btVector3(0, 0, force));
    if(dengioo_input_get_key('A'))
        cube_bodyref->applyCentralImpulse(btVector3(-force, 0, 0));
    if(dengioo_input_get_key('D'))
        cube_bodyref->applyCentralImpulse(btVector3(force, 0, 0));

    if(dengioo_input_get_key('Z'))
        cube_bodyref->applyTorqueImpulse( btVector3(0, force, 0));
    if(dengioo_input_get_key('X'))
        cube_bodyref->applyTorqueImpulse( btVector3(0, -force, 0));

    if(dengioo_input_get_key('E'))
        cube_bodyref->applyTorqueImpulse( btVector3(0, 0, force));
    if(dengioo_input_get_key('Q'))
        cube_bodyref->applyTorqueImpulse( btVector3(0, 0, -force));

    if(dengioo_input_get_key_once('R'))
    {
        btTransform& transform = cube_bodyref->getWorldTransform();

        transform.setOrigin(btVector3(0, 5, 0));
        transform.setRotation(btQuaternion(0, 0, 0));

        cube_bodyref->getMotionState()->setWorldTransform(transform);

        cube_bodyref->setLinearVelocity(btVector3(0.0f, 0.0f, 0.0f));
        cube_bodyref->setAngularVelocity(btVector3(0.0f, 0.0f, 0.0f));
        cube_bodyref->clearForces();
    }

}
extern "C" int basic_world_start(void*)
{
    initworld(&worldref);
    add_tickcb(basic_tickcb);

    prtbf = new char [prtbf_sz];
    testnsl = dengiooscript_nsl_load("./nsl-test.nsl");
    Script scenecam;
    dengiooscript_nsl_get_script("scenecamera", &scenecam, testnsl);

    /* create visuals */
    dengiooscene_new(&scene);
    dengiooscene_queuer_state(scene, DENGIOOSCENE_QUEUER_STATE_PAUSED);

    Camera cam;
    dengioo_camera_setup(&cam);
    dengioo_camera_set_rendermode(DENGIOO_CAMERA_RENDER_FOWARD, &cam);
    cam.clearcolor[0] = 0.1f;
    cam.clearcolor[1] = 0.1f;
    cam.clearcolor[2] = 0.1f;
    cam.clearcolor[3] = 0.1f;

    dengiooscene_ecs_new_entity(&cam_ent);
    dengiooscene_ecs_new_cameracomponent(&cam, &cam_ent->camera_component);
    cam_ent->transform.position[0] = 15.0f;
    cam_ent->transform.position[1] = 15.0f;
    cam_ent->transform.position[2] = 15.0f;
    cam_ent->transform.rotation[0] = -35.0f;
    cam_ent->transform.rotation[1] = 225.0f;
    dengiooscene_ecs_add_script(cam_ent, &scenecam);
    dengiooscene_add_entity(scene, cam_ent);

    Shader stdshdr, shadow2d;
    dengioo_shader_make_standard(DENGIOO_SHADER_STANDARD, &stdshdr);
    dengioo_shader_make_standard(DENGIOO_SHADER_SHADOW2D, &shadow2d);

    Primitive cube, plane;
    dengioo_primitive_gen_cube(&cube, &stdshdr);
    dengioo_primitive_gen_plane(&plane, &stdshdr);

    dengioo_material_setup(&plane_mat);
    dengioo_material_set_shader_color(&stdshdr, &plane_mat);
    dengioo_material_set_shader_shadow(&shadow2d, &plane_mat);
    static const char* texs_plane[][2]=
    {
        {"textures/2d/plane_diff.png", "diffuseTex"},
        {"textures/2d/plane_spec.png", "specularTex"},
    };
    Texture tex_plane[2];
    memset(&tex_plane, 0, sizeof(tex_plane));
    for(size_t i = 0; i < DENGIOO_ARY_SZ(texs_plane); i++)
    {
        void* texmem;
        size_t texmem_ln;
        tex_plane[i].auto_dataonload = 1;
        tex_plane[i].interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;
        dengioo_load_asset(texs_plane[i][0], &texmem, &texmem_ln);
        dengioo_texture_load_mem(texmem, texmem_ln, 1, &tex_plane[i]);
        free(texmem);
        dengioo_material_set_texture(&tex_plane[i], texs_plane[i][1], &plane_mat);
    }

    Entity* plane_ent;
    dengiooscene_ecs_new_entity(&plane_ent);
    dengiooscene_ecs_new_meshcomponent(&plane, &plane_mat, &plane_ent->mesh_component);
    plane_ent->transform.position[0] = 0.0;
    plane_ent->transform.position[1] = 0.0;
    plane_ent->transform.position[2] = 0.0;
    plane_ent->transform.scale[0] = 20.0;
    plane_ent->transform.scale[1] = 0.25;
    plane_ent->transform.scale[2] = 20.0;
    create_rb(plane_ent, DENGIOO_ECS_PHYSICS_COLSHAPE_BOX, NULL, 0.0, NULL);
    dengiooscene_add_entity(scene, plane_ent);

    dengioo_material_setup(&cube2_mat);
    dengioo_material_set_shader_color(&stdshdr, &cube2_mat);
    dengioo_material_set_shader_shadow(&shadow2d, &cube2_mat);

    static const char* texs_cube[][2]=
    {
        {"textures/2d/brickwall.jpg", "diffuseTex"},
        {"textures/2d/brickwall_normal.jpg", "normalTex"}
    };
    Texture tex_cube[2];
    memset(&tex_cube, 0, sizeof(tex_cube));
    for(size_t i = 0; i < DENGIOO_ARY_SZ(texs_cube); i++)
    {
        void* texmem;
        size_t texmem_ln;
        tex_cube[i].interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;
        tex_cube[i].auto_dataonload = 1;
        dengioo_load_asset(texs_cube[i][0], &texmem, &texmem_ln);
        dengioo_texture_load_mem(texmem, texmem_ln, 1, &tex_cube[i]);
        free(texmem);
        dengioo_material_set_texture(&tex_cube[i], texs_cube[i][1], &cube2_mat);
    }

    dengiooscene_ecs_new_entity(&cube_ent);
    dengiooscene_ecs_new_meshcomponent(&cube, &cube2_mat, &cube_ent->mesh_component);
    cube_ent->transform.position[0] = 0.0;
    cube_ent->transform.position[1] = 10.0;
    cube_ent->transform.position[2] = 0.0;
    cube_ent->transform.rotation[2] = 45.0f;
    cube_ent->transform.rotation[1] = -45.0f;
    cube_ent->transform.rotation[0] = -45.0f;
    create_rb(cube_ent, DENGIOO_ECS_PHYSICS_COLSHAPE_BOX, NULL, 10.0, &cube_bodyref);
    dengiooscene_add_entity(scene, cube_ent);
    dengiooutils_rng_set_seedwithtime();

    //feel free to increase pool
    Texture cube_tex_pool[3];
    for(size_t i = 0; i < DENGIOO_ARY_SZ(cube_tex_pool); i++)
    {
        Texture* cube_tex = &cube_tex_pool[i];
        memset(cube_tex, 0, sizeof(Texture));
        float col[] = { 
            dengiooutils_rng_int(255) / 255.0f,
            dengiooutils_rng_int(255) / 255.0f,
            dengiooutils_rng_int(255) / 255.0f};
        //simple color
        //dengioo_texture_make_color(8, 8, col, 3, cube_tex);

        //fancy checkerboard
        float bg[] = {1.0f - col[2], 1.0f - col[1], 1.0f - col[0]};
        dengioo_texture_make_checkerboard(8, 8, 2, col, bg, 0, 3, cube_tex);
    }

    Material cube_mat_pool[4];
    for(size_t i = 0; i < DENGIOO_ARY_SZ(cube_mat_pool); i++)
    {
        dengioo_material_setup(&cube_mat_pool[i]);
        dengioo_material_set_shader_color(&stdshdr, &cube_mat_pool[i]);
        dengioo_material_set_shader_shadow(&shadow2d, &cube_mat_pool[i]);

        int pick = dengiooutils_rng_int(DENGIOO_ARY_SZ(cube_tex_pool));
        Texture* coltex = &cube_tex_pool[pick];
        dengioo_material_set_texture(coltex, "diffuseTex", &cube_mat_pool[i]);
    }

    const int coef = 4;
    const float spread = 1.24;;
    for(int i = -coef; i < coef; i++)
    {
        for(int j = -coef; j < coef; j++)
        {
            Material* cube_mat = &cube_mat_pool[dengiooutils_rng_int(DENGIOO_ARY_SZ(cube_mat_pool))];

            Entity* tiny ; dengiooscene_ecs_new_entity(&tiny);
            tiny->transform.position[0] = (float)i * coef * spread;
            tiny->transform.position[1] = 10.4 * (float)dengiooutils_rng_int(3);
            tiny->transform.position[2] = (float)j * coef * spread;
            tiny->transform.rotation[0] = (float)dengiooutils_rng_int(45);
            tiny->transform.rotation[1] = (float)dengiooutils_rng_int(45);
            tiny->transform.rotation[2] = (float)dengiooutils_rng_int(135);
            dengiooscene_ecs_new_meshcomponent(&cube, cube_mat, &tiny->mesh_component);
            btRigidBody* b;
            create_rb(tiny, DENGIOO_ECS_PHYSICS_COLSHAPE_BOX, NULL, 1.1, &b);
            dengiooscene_add_entity(scene, tiny);
        }
    }

    PointLight pl;
    memset(&pl, 0, sizeof(PointLight));
    dengioo_lighting_light_setup(DENGIOO_LIGHT_POINT, &pl);
    pl.light.strength = 3.0f;
    pl.quadratic = 0.010;
    pl.light.diffuse[0] = 0;
    dengiooscene_ecs_new_entity(&pl_ent);
     dengiooscene_ecs_new_lightcomponent(DENGIOO_LIGHT_POINT, &pl, &pl_ent->light_component);
    pl_ent->transform.position[0] = 0.0f;
    pl_ent->transform.position[1] = 10.0f;
    pl_ent->transform.position[2] = 0.0f;
    dengiooscene_add_entity(scene, pl_ent);
    dengioo_texture_make_color(8, 8, pl.light.diffuse, 3, &pl_ent_gizmo);

    DirLight dl;
    memset(&dl, 0, sizeof(DirLight));
    dl.shadow.enable = 1;
    dl.shadow.shadow_map_size = 512;
    dengioo_lighting_light_setup(DENGIOO_LIGHT_DIR, &dl);
    dl.shadow.far_shadow = 30.0f;
    dl.shadow_ortho = 22.5f;
     dengiooscene_ecs_new_entity(&dl_ent);

    dl_ent->transform.rotation[0] = 45.0;
    dl_ent->transform.rotation[1] = 45.0;
    glm_vec3_fill(dl_ent->transform.position, -10.0f);
    dl_ent->transform.position[1] = 10.0f;
     dengiooscene_ecs_new_lightcomponent(DENGIOO_LIGHT_DIR, &dl, &dl_ent->light_component);
    dengiooscene_add_entity(scene, dl_ent);
    dl_ent_dl = (DirLight*)dl_ent->light_component->light;

    dengiooscene_queuer_state(scene, DENGIOOSCENE_QUEUER_STATE_RUNNING);

    /*TODO: before we actually get a working lighting system,
     * we set number of dynamic lights manually */
    dengioo_shader_set_int(&stdshdr, "nr_pointLights", 1);

    return 1;
}

extern "C" int basic_world_update(void*)
{
    stepworld();

    if(dengioo_input_get_key('1'))
        dl_ent_dl->shadow.max_bias -= 0.001;
    if(dengioo_input_get_key('2'))
        dl_ent_dl->shadow.max_bias += 0.001;

    if(dengioo_input_get_key('3'))
        dl_ent_dl->shadow_ortho -= 0.1;
    if(dengioo_input_get_key('4'))
        dl_ent_dl->shadow_ortho += 0.1;

    if(dengioo_input_get_key('5'))
        dl_ent_dl->shadow.far_shadow -= 0.1;
    if(dengioo_input_get_key('6'))
        dl_ent_dl->shadow.far_shadow += 0.1;

    if(dengioo_input_get_key_once('V'))
        dl_ent_dl->shadow.enable = !dl_ent_dl->shadow.enable;

    dengiooscene_update(scene);

    int w, h;
    dengioo_viewport_get(NULL, NULL, &w, &h);

    dengioogui_panel(0, 0, w, h, cam_ent->camera_component->camera.framebuffer.color, NULL, black_f);
    float fontsz = dengioogui_get_fontsz();
    static const char* staticmessageslist[] =
    {
        "Press WASD to apply movement force",
        "F to apply upthrust",
        "G to apply downthrust",
        "Z to apply -ve upward torque",
        "X to apply +ve upward torque",
        "Q to apply +ve forward torque",
        "E to apply -ve forward torque",
        "R to reset position",
        "Hold RMB and move mouse for camera position. Use scroll wheel to zoom",
        "",
        "+++ SHADOWS +++",
        "V to toggle shadows",
        "Shadow properties:",
    };

    ShadowProp shadowprops[] =
    {
        {"Max Bias +/-0.001 (use 1 or 2)", &dl_ent_dl->shadow.max_bias},
        {"Orthosize +/-0.1 (use 3 or 4)", &dl_ent_dl->shadow_ortho},
        {"Far +/-0.1 (use 5 or 6)", &dl_ent_dl->shadow.far_shadow},
    };

    for(size_t i = 0; i < DENGIOO_ARY_SZ(staticmessageslist); i++)
    {
        dengioogui_text(fontsz / 4, h - fontsz - i * fontsz, staticmessageslist[i], NULL);
    }

    static vec4 orange = {1.0f, 0.5f, 0.3f, 1.0f};
    for(size_t i = 0; i < DENGIOO_ARY_SZ(shadowprops); i++)
    {
        char msg[1024];
        snprintf(msg, sizeof(msg), "%s : %.3f", shadowprops[i].str, *shadowprops[i].val);
        dengioogui_text(fontsz / 4, h - fontsz - i * fontsz - (float)DENGIOO_ARY_SZ(staticmessageslist) * fontsz,  msg, orange);
    }
    vec2 pos2d_light;
    dengioo_camera_world2screen(&cam_ent->camera_component->camera, pl_ent->transform.position, pos2d_light);
    dengioogui_panel(pos2d_light[0], pos2d_light[1], 30, 30, &pl_ent_gizmo, NULL, black_f);

    static char fpstr[100];
    static vec4 yellow = {1.0, 1.0, 0.0, 1.0};

    double delta = dengiooutils_timer_get_delta();
    static double elapsed = 0.0;
    elapsed += delta;
    if(elapsed > 1000.0){
        snprintf(fpstr, sizeof (fpstr), "%s :: FPS : %.1f(%.2fms)", (char*)glGetString(GL_VERSION), 1 / (delta / 1000.0), delta);
        elapsed = 0.0;
    }

    dengioogui_text(fontsz, fontsz, fpstr, yellow);

    dengioogui_panel(1024, 464, 256, 256, &dl_ent_dl->shadow.shadow_map.depth, NULL, black_f);
    return 1;
}
extern "C" int basic_world_terminate(void* args)
{
    delete[] prtbf;
    destroyworld();
    dengiooscene_destroy(scene);
    dengioo_material_destroy(&plane_mat);
    dengioo_material_destroy(&cube2_mat);
    return 1;
}

void basic_tickcb(btDynamicsWorld* world, float ts)
{
    basic_update();
}
