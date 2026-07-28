#include "dengioobulletcommon.h"

typedef struct
{
    const char* str;
    float* val;
}ShadowProp;

void car_tickcb(btDynamicsWorld* world, float ts);
int car_update(Entity* entity);

extern unsigned int rover_obj_ln;
extern unsigned char rover_obj[];
extern unsigned int wheelmap_jpg_ln;
extern unsigned char wheelmap_jpg[];

static const size_t prtbf_sz = 2048;
char* prtbf;
Scene* scene;
int physics_toggle = 1, physics_debugui = 0;
int debugui = 0;
DirLight* dl_ent_dl;
Entity* dl_ent ;
Entity* chassis;
float camdist = 40.0f;
Entity* cam_ent;
Primitive* car_meshes;
Shader stdshdr, shadow2d,sky2d;
Primitive cube, plane;
Material mat_car, mat_wheels, skymat;
Material plane_mat, cube_mat;
Entity* pl_ent;
Texture pl_ent_gizmo;
float black_f[] =  {0.0f, 0.0f, 0.0f, 1.0f};
#ifdef DENGIOO_ANDROID
#define SWBTNS
#endif

btDynamicsWorld* refworld;
const btVector3 wheel_dir(0, -1, 0);
const btVector3 wheel_axle(-1, 0, 0);
const btScalar wheel_rest(0.6);
btDefaultVehicleRaycaster* caster;
btRaycastVehicle* vehicle;
btRaycastVehicle::btVehicleTuning tuning;
btCollisionShape* carbox;
static int added = 0;
Entity* wheels[4];
static float dir_engine, dir_steer, dir_brake;
static int resetonce = 0;

int car_setup_wheel(Entity* entity)
{
    btVector3 connection(entity->transform.position[0],
                         entity->transform.position[1] - 4.0,
                         entity->transform.position[2]);
    btWheelInfo& info = vehicle->addWheel(connection, wheel_dir, wheel_axle, wheel_rest, 1.5, tuning, added < 2);
    info.m_suspensionStiffness = 15.0f;
    info.m_wheelsDampingRelaxation = 0.85f;
    info.m_wheelsDampingCompression = 0.55f;
    if(added < 2 )
        info.m_frictionSlip = 2.0f;
    else
        info.m_frictionSlip = 1.5f;
    info.m_rollInfluence = 0.1f;
    wheels[added] = entity;
    added++;
    return 1;
}

int car_setup_chassis(Entity* entity)
{
    btRigidBody* carbody;

    carbox = new btBoxShape(btVector3(3.5, 1.0, 6.0));

    btTransform local;
    const float carmass = 750.0;
    local.setIdentity();
    local.setOrigin(btVector3(entity->transform.position[0],
                              entity->transform.position[1],
                              entity->transform.position[2]));

    btDefaultMotionState* state = new btDefaultMotionState(local);
    btVector3 inertia(0, 0, 0);
    carbox->calculateLocalInertia(carmass, inertia);

    btRigidBody::btRigidBodyConstructionInfo info(carmass, state, carbox, inertia);
    carbody = new btRigidBody(info);
    refworld->addRigidBody(carbody);

    caster = new btDefaultVehicleRaycaster(refworld);
    vehicle = new btRaycastVehicle(tuning, carbody, caster);

    carbody->setActivationState(DISABLE_DEACTIVATION);
    refworld->addVehicle(vehicle);
    vehicle->setCoordinateSystem(0, 1, 2);

    return 1;
}


extern "C" int car_world_start(void* arg)
{    
    initworld(&refworld);
    add_tickcb(car_tickcb);
    set_timescale(1.25);

    prtbf = new char[prtbf_sz];
    dengiooscene_new(&scene);
    dengiooscene_queuer_state(scene, DENGIOOSCENE_QUEUER_STATE_PAUSED);

    Camera cam;
    dengioo_camera_setup(&cam);
    cam.far = 250.0;
    dengioo_camera_set_rendermode(DENGIOO_CAMERA_RENDER_FOWARD, &cam);
    cam.clearcolor[0] = 0.1f;
    cam.clearcolor[1] = 0.1f;
    cam.clearcolor[2] = 0.1f;
    cam.clearcolor[3] = 1.0f;

    dengiooscene_ecs_new_entity(&cam_ent);
    dengiooscene_ecs_new_cameracomponent(&cam, &cam_ent->camera_component);
    cam_ent->transform.rotation[0] = -35.0f;
    cam_ent->transform.rotation[1] = 225.0f;
    enable_debugdrawer(&cam_ent->camera_component->camera);

    dengiooscene_add_entity(scene, cam_ent);

    dengioo_shader_make_standard(DENGIOO_SHADER_STANDARD, &stdshdr);
    dengioo_shader_make_standard(DENGIOO_SHADER_SHADOW2D, &shadow2d);
    dengioo_shader_make_standard(DENGIOO_SHADER_SKYBOX2D, &sky2d);

    dengioo_primitive_gen_cube(&cube, &stdshdr);
    dengioo_primitive_gen_plane(&plane, &stdshdr);

    dengioo_material_setup(&plane_mat);
    dengioo_material_set_shader_color(&stdshdr, &plane_mat);
    dengioo_material_set_shader_shadow(&shadow2d, &plane_mat);

    dengioo_material_setup(&cube_mat);
    dengioo_material_set_shader_color(&stdshdr, &cube_mat);
    dengioo_material_set_shader_shadow(&shadow2d, &cube_mat);
    cube_mat.properties.specular_power = 512.0f;

    dengioo_material_setup(&skymat);
    dengioo_material_set_shader_color(&sky2d, &skymat);

    void* skytexmem;
    size_t skytexmem_ln;
    Texture skytex;
    memset(&skytex, 0, sizeof(skytex));
    skytex.auto_dataonload = 1;
    if(dengioo_texture_issupprorted(GL_TEXTURE_2D, GL_FLOAT, GL_RGB, GL_RGB))
    {
        skytex.interface = DENGIOO_TEXTURE_INTERFACE_FLOAT;
        skytex.type = GL_FLOAT;
        /* OES_texture_float.txt wants nearest */
        skytex.filter_min = GL_NEAREST;
        skytex.filter_mag = GL_NEAREST;
    }else
    {
        dengiooutils_logging_log("WARNING::skybox has been converted to lower precision 8 bit!");
        skytex.interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;
        skytex.type = GL_UNSIGNED_BYTE;
    }
    dengioo_load_asset("textures/hdri/sunset.hdr", &skytexmem, &skytexmem_ln);
    dengioo_texture_load_mem(skytexmem, skytexmem_ln, 1, &skytex);
    free(skytexmem);
    dengioo_material_set_texture(&skytex, "eqireqMap", &skymat);
    dengiooscene_new_skybox(&cube, &skymat, &scene->skybox);

    static const char* texs_plane[][2]=
    {
        {"textures/2d/plane_diff.png", "diffuseTex"},
        {"textures/2d/plane_spec.png", "specularTex"}
    };
    Texture tex_plane[2];
    memset(&tex_plane, 0, sizeof(tex_plane));
    for(size_t i = 0; i < DENGIOO_ARY_SZ(texs_plane); i++)
    {
        void* texmem;
        size_t texmem_len;
        tex_plane[i].auto_dataonload = 1;
        tex_plane[i].interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;
        dengioo_load_asset(texs_plane[i][0], &texmem, &texmem_len);
        dengioo_texture_load_mem(texmem, texmem_len, 1, &tex_plane[i]);
        free(texmem);
        dengioo_material_set_texture(&tex_plane[i], texs_plane[i][1], &plane_mat);
    }

    Entity* plane_ent ; dengiooscene_ecs_new_entity(&plane_ent);
    dengiooscene_ecs_new_meshcomponent(&plane, &plane_mat, &plane_ent->mesh_component);
    plane_ent->transform.scale[0] = 80.0;
    plane_ent->transform.scale[1] = 0.25;
    plane_ent->transform.scale[2] = 80.0;
    create_rb(plane_ent, DENGIOO_ECS_PHYSICS_COLSHAPE_BOX, NULL, 0.0, NULL);
    dengiooscene_add_entity(scene, plane_ent);

    /* we'll have to render these in a single pass, adding them to scene will degrade performance
     * since each will have its own mesh and material
     */
    int gencoef = 3;
    for(int i = -gencoef; i < gencoef; i++)
    {
        for(int j = -gencoef; j < gencoef; j++)
        {
            Entity* cube_ent ; dengiooscene_ecs_new_entity(&cube_ent);
            cube_ent->transform.scale[0] = 3.0;
            cube_ent->transform.scale[1] = 0.4;
            cube_ent->transform.scale[2] = 3.0;
            cube_ent->transform.position[0] = i + (i * 15);
            cube_ent->transform.position[1] = abs((i * j)) / (float)gencoef;
            cube_ent->transform.position[2] = j + (j * 10);
            dengiooscene_ecs_new_meshcomponent(&cube, &cube_mat, &cube_ent->mesh_component);
            create_rb(cube_ent, DENGIOO_ECS_PHYSICS_COLSHAPE_BOX, NULL, 0.0, NULL);
            dengiooscene_add_entity(scene, cube_ent);
        }
    }
    /* walls **/
    float wallheight = 2.5f;
    float walllength = plane_ent->transform.scale[0];
    float wallthicl = 0.5f;
    static const float wallpos[][2] = 
    {
        {-1.0f,  0.0f},
        { 1.0f,  0.0f},
        { 0.0f, -1.0f},
        { 0.0f,  1.0f}
    };
    for(int i = 0; i < 4; i++)
    {
        Entity* wall ; dengiooscene_ecs_new_entity(&wall);
        wall->transform.scale[0] = wallthicl; 
        wall->transform.scale[1] = wallheight;
        wall->transform.scale[2] = walllength;
        wall->transform.position[0] = wallpos[i][0] * walllength;
        wall->transform.position[1] = wallheight;
        wall->transform.position[2] = wallpos[i][1] * walllength;
        dengiooscene_ecs_new_meshcomponent(&cube, &cube_mat, &wall->mesh_component);
        if(i > 1)
            wall->transform.rotation[1] += 90.0f;
        create_rb(wall, DENGIOO_ECS_PHYSICS_COLSHAPE_BOX, NULL, 0.0, NULL);
        dengiooscene_add_entity(scene, wall);
    }

    for(int i = 1; i < 10; i++)
    {
        Entity* cubestack ; dengiooscene_ecs_new_entity(&cubestack);
        btRigidBody* bodyref;
        glm_vec3_scale(cubestack->transform.scale, 2.0, cubestack->transform.scale);
        cubestack->transform.position[1] += i + (i * 5.0);
        cubestack->transform.position[2] = 10.0;
        dengiooscene_ecs_new_meshcomponent(&cube, &cube_mat, &cubestack->mesh_component);
        create_rb(cubestack, DENGIOO_ECS_PHYSICS_COLSHAPE_BOX, NULL, 1.0, &bodyref);
        dengiooscene_add_entity(scene, cubestack);

    }
    /* car */
    Texture tex_black, tex_random, wheelmap;
    dengioo_texture_make_color(2, 2, black_f, 3, &tex_black);
    static float randcol[3];

    for(int i = 0; i < 3; i++)
    {
        randcol[i] = dengiooutils_rng_int(256) / 256.0;
    }
    dengioo_texture_make_color(2, 2, randcol, 3, &tex_random);

    /* mesh */
    size_t car_meshes_n;

    car_meshes = dengioomodel_load_mem(DENGIOO_MODEL_FORMAT_OBJ, rover_obj, rover_obj_ln,
            &car_meshes_n,&stdshdr);

    /* material */

    dengioo_material_setup(&mat_car);
    dengioo_material_set_shader_color(&stdshdr, &mat_car);
    dengioo_material_set_shader_shadow(&shadow2d, &mat_car);
    mat_car.properties.specular_power = 1024.0f;
    memcpy(mat_car.properties.specular, randcol, sizeof(randcol));

    dengioo_material_set_texture(&tex_random, "diffuseTex", &mat_car);

    dengioo_material_setup(&mat_wheels);
    dengioo_material_set_shader_color(&stdshdr, &mat_wheels);
    dengioo_material_set_shader_shadow(&shadow2d, &mat_wheels);

    memset(&wheelmap, 0, sizeof(wheelmap));
    wheelmap.interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;
    wheelmap.auto_dataonload = 1;
    dengioo_texture_load_mem(wheelmap_jpg, wheelmap_jpg_ln, 1, &wheelmap);

    dengioo_material_set_texture(&wheelmap, "diffuseTex", &mat_wheels);

//    for(size_t i = 0; i < 4; i++)
//    {
//        Entity* e = dengiooscene_ecs_new_entity();
//        e->transform.position[1] = 0.0;
//        e->mesh_component = dengiooscene_ecs_new_meshcomponent(&car_meshes[i], &mat_car);
//        dengiooscene_add_entity(scene, e);
//    }
    dengiooscene_ecs_new_entity(&chassis);
    //dengiooscene_ecs_add_script(chassis, &car);

    chassis->transform.manualtransform = 1;
    chassis->transform.position[1] = 4.0;
    dengiooscene_ecs_new_meshcomponent(&car_meshes[0], &mat_car, &chassis->mesh_component);

    car_setup_chassis(chassis);
    dengiooscene_add_entity(scene, chassis);
    static const float axlediff = 3.4f;
    static const float suspensionpoint = 4.0f;

    vec3 wheel_poses[] =
    {
      {axlediff, suspensionpoint, axlediff},
      {-axlediff, suspensionpoint, axlediff},
      {axlediff, suspensionpoint, -axlediff},
      {-axlediff, suspensionpoint, -axlediff}
    };

    for(int i = 0; i < 4; i++)
    {
        Entity* wheel ; dengiooscene_ecs_new_entity(&wheel);
        Entity* wheelroot ; dengiooscene_ecs_new_entity(&wheelroot);
        memcpy(wheelroot->transform.position, wheel_poses[i], sizeof(vec3));
        if(i % 2 == 0)
            wheel->transform.rotation[1] = 0;
        else
            wheel->transform.rotation[1] = 180;
        dengiooscene_ecs_new_meshcomponent(&car_meshes[1], &mat_wheels, &wheel->mesh_component);
        dengiooscene_ecs_parent(wheelroot, wheel);
        car_setup_wheel(wheelroot);
        dengiooscene_add_entity(scene, wheelroot);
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
    dl.shadow.shadow_map_size = 1024;
    dengioo_lighting_light_setup(DENGIOO_LIGHT_DIR, &dl);
//    dl.shadow.pcf = 1;
    dl.light.strength *= 2.f;
    dl.shadow.max_bias = 0.004f;
    dl.shadow.far_shadow = 230.0f;
    dl.shadow_ortho = 115.0f;
    dengiooscene_ecs_new_entity(&dl_ent);
    dl_ent->transform.rotation[0] = -45.0;
    dl_ent->transform.rotation[1] = 45.0;
    glm_vec3_fill(dl_ent->transform.position, -80.0f);
    dl_ent->transform.position[1] = 80.0f;
    dengiooscene_ecs_new_lightcomponent(DENGIOO_LIGHT_DIR, &dl, &dl_ent->light_component);
    dengiooscene_add_entity(scene, dl_ent);
    dl_ent_dl = (DirLight*)dl_ent->light_component->light;

    dengiooscene_queuer_state(scene, DENGIOOSCENE_QUEUER_STATE_RUNNING);
    return 1;
}

int car_update(Entity* entity, float ts)
{
    vec3 b;
    glm_vec3_copy(chassis->transform.position, b);
    glm_vec3_adds(b, camdist, b);
    glm_vec3_lerp(cam_ent->transform.position, b, ts * 2.0f, cam_ent->transform.position);

    phy2ent(vehicle->getChassisWorldTransform(), entity);

    if(resetonce)
    {
        resetonce = 0;
        btTransform transform;
        transform.setIdentity();

        transform.setOrigin(btVector3(0, 5, 0));
        transform.setRotation(btQuaternion(0, 0, 0));

        vehicle->getRigidBody()->setWorldTransform(transform);
        vehicle->getRigidBody()->getMotionState()->setWorldTransform(transform);

        vehicle->getRigidBody()->setLinearVelocity(btVector3(0.0f, 0.0f, 0.0f));
        vehicle->getRigidBody()->setAngularVelocity(btVector3(0.0f, 0.0f, 0.0f));
        vehicle->getRigidBody()->clearForces();
    }
    for(int i = 0; i < 4; i++)
    {
        if(i == 0 || i == 1){
            vehicle->setSteeringValue(0.5 * dir_steer, i);
        }else
        {
            /* 4x4 steer */
            vehicle->setSteeringValue(0.5 * -dir_steer * dir_brake, i);
        }
        vehicle->setBrake(100.0 * dir_brake, i);
        vehicle->applyEngineForce(1500.0 * dir_engine, i);

        phy2ent(vehicle->getWheelTransformWS(i), wheels[i]);
    }

    return 1;
}

extern "C" int car_world_update(void* arg)
{
    stepworld();

    double delta = dengiooutils_timer_get_delta();
    double delta_s = delta / 1000.0;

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
    if(dengioo_input_get_key_once('B'))
        dl_ent_dl->shadow.pcf = !dl_ent_dl->shadow.pcf;
    if(dengioo_input_get_key_once('P')){
        physics_toggle = !physics_toggle;
        if(physics_toggle)
            set_timescale(1.125);
        else
            set_timescale(0);
    }
    if(dengioo_input_get_key_once('G'))
        debugui = !debugui;
    if(dengioo_input_get_key_once('H'))
        physics_debugui = !physics_debugui;

    static const float lerpspeed = 5.0f;
#ifndef SWBTNS
    if(dengioo_input_get_key('W'))
        dir_engine = 1;
    else if(dengioo_input_get_key('S'))
        dir_engine = -1;
    else
        dir_engine = 0;

    if(dengioo_input_get_key('D'))
        dir_steer = glm_lerp(dir_steer, -1.0f, delta_s * lerpspeed);
    else if(dengioo_input_get_key('A'))
        dir_steer = glm_lerp(dir_steer, 1.0f, delta_s * lerpspeed);
    else 
        dir_steer = glm_lerp(dir_steer, 0.0f, delta_s * lerpspeed);

    if(dengioo_input_get_key('X'))
        dir_brake = 1;
    else
        dir_brake = 0;

    if(dengioo_input_get_key_once('R'))
    {
        resetonce = 1;
    }

#endif

    dengiooscene_update(scene);

    if(dengioo_input_get_key('E'))
        camdist += 10.0 * (delta / 1000.0);
    if(dengioo_input_get_key('C'))
        camdist -= 10.0 * (delta / 1000.0);

    
    int w, h;
    dengioo_viewport_get(NULL, NULL, &w, &h);

    dengioogui_panel(0, 0, w, h, cam_ent->camera_component->camera.framebuffer.color, NULL, black_f);
    if(physics_debugui){
        glLineWidth(1.0f);
        refworld->debugDrawWorld();
    }
    float fontsz = dengioogui_get_fontsz();
    static const char* staticmessageslist[] =
    {
        "Press W/S to accelarate/brake",
        "A/D to steer left/right",
        "X to brake or 4x4 steer",
        "R to reset position",
        "E/C increase/decrease camera distance",
        "B toggle soft shadow with PCF (WILL CAUSE LAG)",
        "P toggle physics",
        "H toggle physics debug (WILL CAUSE LAG!)",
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

    int shadowdgbsz = 128;
    static vec4 yellow = {1.0, 1.0, 0.0, 1.0};
    if(debugui){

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


    dengioogui_panel(w - shadowdgbsz - fontsz, h - shadowdgbsz - fontsz,
            shadowdgbsz, shadowdgbsz, &dl_ent_dl->shadow.shadow_map.depth, NULL, black_f);

    }

    static char fpstr[100];
    static double elapsed = 0.0;
    static uint32_t frames = 0;
    elapsed += delta;
    frames++;
    if(elapsed > 1000.0){
        snprintf(fpstr, sizeof (fpstr), "%s :: FPS : %d(%.2fms)", (char*)glGetString(GL_VERSION), frames, delta);
        elapsed = 0.0;
        frames = 0;
    }
    dengioogui_text(fontsz, fontsz, fpstr, yellow);
    char speed[128];
    snprintf(speed, sizeof(speed), "Speed: %.1f Km/h", vehicle->getCurrentSpeedKmHour());

    dengioogui_text(fontsz, fontsz * 2, speed, NULL);
    dengioogui_text(fontsz, fontsz * 3, "Press G to toggle debug UI and controls help", NULL);
#ifdef SWBTNS
    float btnoffset = 30;
    float btnwidth = 200;
    float btnheight = 200;
    float btnspace = 10;
    dengioogui_set_button_repeatable(1);
    int down = 0;
    if(dengioogui_button(btnoffset, (h / 3.75) - (btnheight / 2.0), btnwidth, btnheight, "A", NULL))
    {
        down = 1;
        dir_steer = glm_lerp(dir_steer, 1.0f, delta_s * lerpspeed);
    }
    if(dengioogui_button(btnwidth + (2.0 * btnoffset), (h / 3.75) - (btnheight / 2.0), btnwidth, btnheight, "D", NULL))
    {
        down = 1;
        dir_steer = glm_lerp(dir_steer, -1.0f, delta_s * lerpspeed);
    }

    if (!down)
        dir_steer = glm_lerp(dir_steer, 0.0f, delta_s * lerpspeed);

    dir_engine = 0;
    if(dengioogui_button(w - btnoffset - btnwidth, btnoffset, btnwidth, btnheight, "W", NULL))
    {
        dir_engine = 1;
    }
    if(dengioogui_button(w - btnoffset - (2.0 * btnwidth) - (2.0 * btnspace), btnoffset, btnwidth, btnheight, "S", NULL))
    {
        dir_engine = -1;
    }

    if(dengioogui_button(w - btnoffset - (3.0 * btnwidth) - (3.0 * btnspace), btnoffset, btnwidth, btnheight, "X", NULL))
    {
        dir_brake = 1;
    }else{
        dir_brake = 0;
    } 

    btnwidth /= 2.0f;
    btnoffset /= 2.0f;
    dengioogui_set_button_repeatable(0);
    if(dengioogui_button(w - fontsz - shadowdgbsz - btnoffset - btnwidth
                , h - fontsz - (btnheight / 2.0f), btnwidth, btnheight / 2.0f, "R", NULL))
        resetonce = 1;

    if(dengioogui_button(w - fontsz - shadowdgbsz - btnoffset - btnwidth
                , h - fontsz - btnoffset - btnheight, btnwidth, btnheight / 2.0f, "V", NULL)) 
        dl_ent_dl->shadow.enable = !dl_ent_dl->shadow.enable;
    if(dengioogui_button(w - fontsz - shadowdgbsz - (3.0f * btnoffset) - (3.0f * btnwidth)
                , h - fontsz - (btnheight / 2.0f), btnwidth, btnheight / 2.0f, "B", NULL))  
        dl_ent_dl->shadow.pcf = !dl_ent_dl->shadow.pcf;
    if(dengioogui_button(w - fontsz - shadowdgbsz - (4.0f * btnoffset) - (4.0f * btnwidth)
                , h - fontsz - (btnheight / 2.0f), btnwidth, btnheight / 2.0f, "P", NULL))  
        physics_toggle = !physics_toggle;
    if(dengioogui_button(w - fontsz - shadowdgbsz - (5.0f * btnoffset) - (5.0f * btnwidth)
                , h - fontsz - (btnheight / 2.0f), btnwidth, btnheight / 2.0f, "G", NULL))  
        debugui = !debugui;
    if(dengioogui_button(w - fontsz - shadowdgbsz - (6.0f * btnoffset) - (6.0f * btnwidth)
                , h - fontsz - (btnheight / 2.0f), btnwidth, btnheight / 2.0f, "H", NULL))  
        physics_debugui = !physics_debugui;

    dengioogui_set_button_repeatable(1);
    if(dengioogui_button(w - fontsz - shadowdgbsz - (2.0f * btnoffset) - (2.0f * btnwidth)
                , h - fontsz - (btnheight / 2.0f), btnwidth, btnheight / 2.0f, "E", NULL))  
        camdist += 10.0 * (delta / 1000.0);

    if(dengioogui_button(w - fontsz - shadowdgbsz - (2.0f * btnoffset) - (2.0f * btnwidth)
                , h - fontsz - btnoffset - btnheight, btnwidth, btnheight / 2.0f, "C", NULL)) 
        camdist -= 10.0 * (delta / 1000.0);


    dengioogui_set_button_repeatable(0);

    #endif

    return 1;
}

extern "C" int car_world_terminate(void* args)
{
    dengiooscene_destroy(scene);
    delete[] prtbf;
    free(car_meshes);
    dengioo_shader_destroy(&stdshdr);
    dengioo_shader_destroy(&shadow2d);
    dengioo_material_destroy(&plane_mat);
    dengioo_material_destroy(&mat_car);
    dengioo_material_destroy(&cube_mat);
    dengioo_material_destroy(&mat_wheels);
    dengioo_material_destroy(&skymat);
    delete carbox;
    delete vehicle;
    delete caster;
    destroyworld();


    return 1;
}

void car_tickcb(btDynamicsWorld* world, float ts)
{
    car_update(chassis, ts);
}
