#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <dengioo/dengioo.h>

//void prt (Entity* ent)
//{
//    dengiooutils_logging_log("INFO::prt parent %u. children %zu", ent->entity_id, ent->children_count);
//    size_t children_count = ent->children_count;

//    for (size_t i = 0; i < children_count; i++) {
//        Entity* child = ent->children[i];
//        dengiooutils_logging_log("WARNING::prt child %u. parent %u", child->entity_id, child->parent->entity_id);
//        prt(child);
//    }
//}

int testdengioo_scece_ecs_main(int argc, char **argv)
{
    int camscl = 0, usensl = 0, dumpscene = 0;

    for(int i = 0; i < argc; i++)
    {
        char* arg = argv[i];
        char* v = argv[i + 1];
        if(arg && v && strstr("-camscl", arg))
        {
            camscl = strtod(v, NULL);
        }

        if(arg && strstr("-usensl", arg))
        {
            usensl = 1;
        }
        if(arg && strstr("-dumpscene", arg))
        {
            dumpscene = 1;
        }
    }

    if(!dengiooscript_isinit())
        usensl = 1;


    NSL nsl = NULL;
    nsl = dengiooscript_nsl_load("nsl-test.nsl");
    if(!nsl)
    {
        dengiooutils_logging_log("ERROR::nsl-test.nsl not found. place it next to executable");
        return -1;
    }
    dengiooutils_logging_log("INFO::NSL loaded!");

    if(!usensl)
        dengiooutils_logging_log("you can pass -usensl to use native scripting library alternative");

    Entity* ent1 ; dengiooscene_ecs_new_entity(&ent1);
    Entity* ent2 ; dengiooscene_ecs_new_entity(&ent2);
    Entity* ent3 ; dengiooscene_ecs_new_entity(&ent3);
    Entity* ent4 ; dengiooscene_ecs_new_entity(&ent4);
    Entity* ent5 ; dengiooscene_ecs_new_entity(&ent5);
    Entity* ent6 ; dengiooscene_ecs_new_entity(&ent6);
    Entity* ent7 ; dengiooscene_ecs_new_entity(&ent7);
    Entity* ent8 ; dengiooscene_ecs_new_entity(&ent8);
    Entity* ent9 ; dengiooscene_ecs_new_entity(&ent9);
    Entity* ent10 ; dengiooscene_ecs_new_entity(&ent10);
    Entity* ent11 ; dengiooscene_ecs_new_entity(&ent11);
    Entity* ent12 ; dengiooscene_ecs_new_entity(&ent12);
    Entity* ent13 ; dengiooscene_ecs_new_entity(&ent13);

    dengiooscene_ecs_parent(ent6, ent7);
    dengiooscene_ecs_parent(ent6, ent8);
    dengiooscene_ecs_parent(ent6, ent9);
    dengiooscene_ecs_parent(ent4, ent5);
    dengiooscene_ecs_parent(ent4, ent6);
    dengiooscene_ecs_parent(ent2, ent3);
    dengiooscene_ecs_parent(ent2, ent4);

    dengiooscene_ecs_parent(ent10, ent11);
    dengiooscene_ecs_parent(ent10, ent12);

    Camera cam;
    dengioo_camera_setup(&cam);
    dengioo_camera_set_rendermode(DENGIOO_CAMERA_RENDER_FOWARD,&cam);

    if(camscl)
    {
        int max;
        glGetIntegerv(GL_MAX_TEXTURE_SIZE, &max);
        if(camscl * 16 > max)
        {
            dengiooutils_logging_log("WARNING::you passed a scale your GPU cannot possibly handle. Try passing %d you madlad!", max / 16);
        }

        dengioo_camera_resize(&cam, 16 * camscl, 9 * camscl);
        dengiooutils_logging_log("INFO::scaled to %dx%d", cam.render_width, cam.render_height);
    }else
    {
        dengiooutils_logging_log("pass a scaler 1 - 100 to scale camera 1 aspect ratio with -camscl <scaler>. this allow rendering beyond the screen resolution. values more than 150 may greatly affect performance or exceed memory limitations!");
    }

    cam.clearcolor[0] = 1.0f;
    cam.clearcolor[1] = 0.2f;
    cam.clearcolor[2] = 0.2f;

    dengiooscene_ecs_new_cameracomponent(&cam, &ent13->camera_component);
    Script scenecamera;
    /* this demonstrates a nice mix of nsl and python script. NOT BECAUSE 
     * I TOTALLY DONT WANT TO WRITE ONE!
     */
    dengiooscript_nsl_get_script("scenecamera", &scenecamera, nsl);
    dengiooscene_ecs_add_script(ent13, &scenecamera);
   
    Shader stdshdr;
    Shader dftshdr;
    Shader shadow2d;
    Shader shadow3d;
    Shader skycube;

    dengioo_shader_make_standard(DENGIOO_SHADER_STANDARD, &stdshdr);
    dengioo_shader_make_standard(DENGIOO_SHADER_DEFAULT, &dftshdr);
    dengioo_shader_make_standard(DENGIOO_SHADER_SHADOW2D, &shadow2d);
    dengioo_shader_make_standard(DENGIOO_SHADER_SHADOW3D, &shadow3d);
    dengioo_shader_make_standard(DENGIOO_SHADER_SKYBOXCUBE, &skycube);

    Material cube_mat,duck_mat,dft_mat, skymat;

    dengioo_material_setup(&cube_mat);
    cube_mat.properties.specular_power = 128.0f;
    dengioo_material_setup(&duck_mat);
    duck_mat.properties.specular_power = 256.0f;
    dengioo_material_setup(&dft_mat);
    dengioo_material_setup(&skymat);

    dengioo_material_set_shader_color(&stdshdr,&cube_mat);
    dengioo_material_set_shader_color(&stdshdr,&duck_mat);
    dengioo_material_set_shader_color(&dftshdr,&dft_mat);
    dengioo_material_set_shader_color(&skycube,&skymat);

    dengioo_material_set_shader_shadow(&shadow2d, &cube_mat);
    dengioo_material_set_shader_shadow(&shadow2d, &duck_mat);
    dengioo_material_set_shader_shadow3d(&shadow3d, &cube_mat);
    dengioo_material_set_shader_shadow3d(&shadow3d, &duck_mat);

    Primitive cube,plane;
    dengioo_primitive_gen_cube(&cube,&stdshdr);
    dengioo_primitive_gen_plane(&plane,&stdshdr);

    static const int prtbf_sz=2048;
    char prtbf[prtbf_sz];
    void* mem; size_t memsz;

    if(!dengioo_load_asset("models/duck.obj", &mem, &memsz)){
        dengiooutils_logging_log("ERROR::cant load models/duck.obj");
        return 1;
    }
    Primitive* duck = dengioomodel_load_mem(DENGIOO_MODEL_FORMAT_OBJ,mem, memsz, NULL,&stdshdr);
    free(mem);

    Script duckscript;
    if(usensl)
    {
        dengiooscript_nsl_get_script("moveduck", &duckscript, nsl);
    }else
    {
#ifdef DENGIOO_SCRIPTING_PYTHON
    const char* duckscriptfile = "scripts/moveduck.py";
    if(!dengioo_load_asset(duckscriptfile, &mem, &memsz)){
        dengiooutils_logging_log("ERROR::cant load %s", duckscriptfile);
        return 1;
    }
    dengiooscript_python_compile(mem, duckscriptfile, &duckscript);
    free(mem);
#endif
    }
    dengiooscene_ecs_add_script(ent3, &duckscript);
    //note the same script can be added to other entities for the same effects:
    //dengiooscene_ecs_add_script(ent1, &duckscript);
    //dengiooscene_ecs_add_script(ent2, &duckscript);

    Script pingpongscale;
    if(usensl)
    {
        dengiooscript_nsl_get_script("pingpongscale", &pingpongscale, nsl);
    }else
    {
    #ifdef DENGIOO_SCRIPTING_PYTHON
        char* pingpongscalefile = "scripts/pingpongscale.py";
        if(!dengioo_load_asset(pingpongscalefile, &mem, &memsz)){
            dengiooutils_logging_log("ERROR::cant load %s", pingpongscalefile);
            return 1;
        }
        dengiooscript_python_compile(mem, pingpongscalefile, &pingpongscale);
        free(mem);
    #endif
    }
    dengiooscene_ecs_add_script(ent7, &pingpongscale);

    //load separated planes
    if(!dengioo_load_asset("models/sperated-planes.obj", &mem, &memsz)){
        dengiooutils_logging_log("ERROR::cant load models/sperated-planes.obj");
        return 1;
    }
    size_t n_planes = 0;
    Primitive* sep_planes = dengioomodel_load_mem(DENGIOO_MODEL_FORMAT_OBJ, mem, memsz,&n_planes,&stdshdr);
    free(mem);

    //Entity** child_sep = NULL;
    Entity* ent15 ; dengiooscene_ecs_new_entity(&ent15);

    Material sep_planes_mat;
    dengioo_material_setup(&sep_planes_mat);

    dengioo_material_set_shader_color(&stdshdr,&sep_planes_mat);
    dengioo_material_set_shader_shadow(&shadow2d, &sep_planes_mat);
    sep_planes_mat.shader_color.hint= DENGIOO_SHADER_SCENEQUEUER_SHADERHINT_TRANSPARENT;
    sep_planes_mat.properties.alpha = 0.75f;

    Texture sep_plane_tex;
    memset(&sep_plane_tex,0,sizeof (Texture));
    sep_plane_tex.auto_dataonload=1;
    sep_plane_tex.interface=DENGIOO_TEXTURE_INTERFACE_8_BIT;

    char* texinfos[2][2] = 
    {
        {"diffuseTex", "cube_diff.png"},
        {"specularTex", "cube_spec.png"},
    };
    for(int i = 0; i < 2; i++)
    {
        snprintf(prtbf,prtbf_sz,"textures/2d/%s",
                texinfos[i][1]);
        if(!dengioo_load_asset(prtbf, &mem, &memsz))
        {
            dengiooutils_logging_log("ERROR::cant load %s", prtbf);
            return 1;
        }
        dengioo_texture_load_mem(mem, memsz,1,&sep_plane_tex);
        dengioo_material_set_texture(&sep_plane_tex,texinfos[i][0],&sep_planes_mat);
        free(mem);
    }

    if(n_planes)
    {
        //child_sep = dengiooscene_ecs_new_entity_n(n_planes);
        for(size_t i = 0; i < n_planes; i++)
        {
            Entity* ent ; dengiooscene_ecs_new_entity(&ent);
            if(ent)
            {
                ent->transform.position[1] = (float)i / (float)n_planes;
                ent->transform.rotation[1] = i * 10.0f;

                dengiooscene_ecs_new_meshcomponent(&sep_planes[i], &sep_planes_mat, &ent->mesh_component);
                dengiooscene_ecs_parent(ent15, ent);
            }
        }
    }
    Script constantrotation;
    if(usensl)
    {
        dengiooscript_nsl_get_script("constantrotation", &constantrotation, nsl);
    }else
    {
#ifdef DENGIOO_SCRIPTING_PYTHON
        char* contantrotationfile = "scripts/constantrotation.py";
        if(!dengioo_load_asset(contantrotationfile, &mem, &memsz))
        {
            dengiooutils_logging_log("ERROR::cant load %s", contantrotationfile);
            return 1;
        }
        dengiooscript_python_compile(mem, contantrotationfile, &constantrotation);
        free(mem);
#endif
    }
    dengiooscene_ecs_add_script(ent15, &constantrotation);

    DirLight dLight;
    memset(&dLight,0,sizeof (DirLight));
    dLight.shadow.enable = 1;
    dLight.shadow.shadow_map_size = 1024;
    dengioo_lighting_setup_dirlight(&dLight);
    dLight.light.strength=0.2f;

    PointLight pLight;
    memset(&pLight,0,sizeof (PointLight));
    pLight.shadow.enable = 1;
    pLight.shadow.shadow_map_size = 512;
    dengioo_lighting_setup_pointlight(&pLight);
    pLight.light.diffuse[2] = 0;
    pLight.light.specular[2] = 0;
    pLight.light.strength=1.95f;

    Entity* ent_plight ; dengiooscene_ecs_new_entity(&ent_plight);
    Entity* ent_dlight ; dengiooscene_ecs_new_entity(&ent_dlight);
    dengiooscene_ecs_new_lightcomponent(DENGIOO_LIGHT_DIR,
            &dLight,
            &ent_dlight->light_component);

    dengiooscene_ecs_new_lightcomponent(DENGIOO_LIGHT_POINT,
            &pLight,
            &ent_plight->light_component);

    ent_plight->transform.position[0] = 5.5f;
    ent_plight->transform.position[1] = 5.5f;

    glm_vec3_fill(ent_dlight->transform.position, -10.0f);
    ent_dlight->transform.position[1] = 10.0f;

    ent_dlight->transform.rotation[0] = 45.0;

    Entity* ent_sLight;
    SpotLight sLight;
    memset(&sLight, 0, sizeof(sLight));
    dengioo_lighting_light_setup(DENGIOO_LIGHT_SPOT, &sLight);
    sLight.pointLight.light.diffuse[0] = 1.0f;
    dengiooscene_ecs_new_entity(&ent_sLight);
    dengiooscene_ecs_new_lightcomponent(DENGIOO_LIGHT_SPOT, &sLight, &ent_sLight->light_component);
    ent_sLight->transform.rotation[0] = -45.0f;
    ent_sLight->transform.rotation[1] = 135.0f;
    glm_vec3_fill(ent_sLight->transform.position, 3.0f);

    Script pingpongposition;
    if(usensl)
    {
        dengiooscript_nsl_get_script("pingpongposition", &pingpongposition, nsl);
    }else
    {
        
#ifdef DENGIOO_SCRIPTING_PYTHON
         char* pingpongpositionfile = "scripts/pingpongposition.py";
         if(!dengioo_load_asset(pingpongpositionfile, &mem, &memsz))
         {
             dengiooutils_logging_log("ERROR::cant load %s", pingpongpositionfile);
             return 1;
         }
        dengiooscript_python_compile(mem, pingpongpositionfile, &pingpongposition);
        free(mem);
#endif
    }
    dengiooscene_ecs_add_script(ent_plight, &pingpongposition);

    Texture duck_tex;
    memset(&duck_tex,0,sizeof (Texture));
    duck_tex.auto_dataonload=1;
    duck_tex.interface=DENGIOO_TEXTURE_INTERFACE_8_BIT;

    if(!dengioo_load_asset("textures/2d/duck.png", &mem, &memsz))
    {
        dengiooutils_logging_log("ERROR::cant load textures/2d/duck.png");
        return 1;
    }
    dengioo_texture_load_mem(mem, memsz,1,&duck_tex);
    free(mem);

    dengioo_material_set_texture(&duck_tex,"diffuseTex",&duck_mat);
    dengiooscene_ecs_new_meshcomponent(duck, &duck_mat, &ent3->mesh_component);

    dengiooutils_rng_set_seedwithtime();
    //feel free to increase pool
    Texture cube_tex_pool[6];
    for(size_t i = 0; i < DENGIOO_ARY_SZ(cube_tex_pool); i++)
    {
        Texture* cube_tex = &cube_tex_pool[i];
        memset(cube_tex, 0, sizeof(Texture));
        float col[] = { (float)dengiooutils_rng_int(255) / 255.,
                          (float)dengiooutils_rng_int(255) / 255.,
                          (float)dengiooutils_rng_int(255) / 255.};
        //simple color
        //dengioo_texture_make_color(8, 8, col, 3, cube_tex);

        //fancy checkerboard
        float bg[] = {1. - col[2], 1. - col[1], 1. - col[0]};
        dengioo_texture_make_checkerboard(8, 8, 2, col, bg, 0, 3, cube_tex);
    }
    dengiooscene_ecs_new_meshcomponent(&plane, &cube_mat, &ent1->mesh_component);
    dengioo_material_set_texture(&cube_tex_pool[dengiooutils_rng_int(DENGIOO_ARY_SZ(cube_tex_pool))],"diffuseTex", &ent1->mesh_component->material);
    dengiooscene_ecs_new_meshcomponent(&cube, &cube_mat, &ent6->mesh_component);
    dengioo_material_set_texture(&cube_tex_pool[dengiooutils_rng_int(DENGIOO_ARY_SZ(cube_tex_pool))],"diffuseTex", &ent6->mesh_component->material);
    dengiooscene_ecs_new_meshcomponent(&cube, &cube_mat, &ent7->mesh_component);
    dengioo_material_set_texture(&cube_tex_pool[dengiooutils_rng_int(DENGIOO_ARY_SZ(cube_tex_pool))],"diffuseTex", &ent7->mesh_component->material);
    /*
     *            SCENE -- 13(camera),14=grid
     *            |    |
     *            1    10
     *                 / \
     *                11 12
     *           ...
     *            2
     *           / \
     *          3   4
     *            / \
     *           5   6
     *             / | \
     *            7  8 9
     */

//    prt(ent1);
    vec3 p={6.f,6.f,6.f};
    memcpy(ent13->transform.position,p,sizeof (vec3));
    p[0] = -45.0f, p[1] = 225.0f, p[2] = 0.0f;
    memcpy(ent13->transform.rotation,p,sizeof (vec3));

    p[0]=0.3f,p[1]=2.9f,p[2]=1.0f;
    memcpy(ent6->transform.position,p,sizeof (vec3));

    p[0]=2.0f,p[1]=-2.0f,p[2]=1.0f;
    memcpy(ent7->transform.position,p,sizeof (vec3));

    p[0]=5.0f,p[1]=5.0f,p[2]=5.0f;
    memcpy(ent1->transform.scale,p,sizeof (vec3));

    p[0]=4.0f,p[1]=2.0f,p[2]=1.0f;
    memcpy(ent3->transform.position,p,sizeof (vec3));

    p[0]=3.0f,p[1]=3.0f,p[2]=3.0f;
    memcpy(ent15->transform.position,p,sizeof (vec3));

    ent3->transform.rotation[1]=45.f;

    ent6->transform.rotation[1]=5.f;

    Scene* scene ; dengiooscene_new(&scene);
    dengiooscene_queuer_state(scene, DENGIOOSCENE_QUEUER_STATE_PAUSED);

    dengiooscene_add_entity(scene, ent1);
    dengiooscene_add_entity(scene, ent2);
    dengiooscene_add_entity(scene, ent10);
    dengiooscene_add_entity(scene, ent13);
    dengiooscene_add_entity(scene, ent15);

    dengiooscene_add_entity(scene, ent_plight);
    dengiooscene_add_entity(scene, ent_dlight);
    dengiooscene_add_entity(scene, ent_sLight);

    int activecam = 1;
    static const int multicam_n = 3;
    Camera* multicam_c[multicam_n + 2];
    Camera dummyfb;
    dengioo_viewport_get(NULL, NULL, &dummyfb.render_width, &dummyfb.render_height);
    multicam_c[0] = &dummyfb;
    multicam_c[1] = &cam;

    Entity* multicam[multicam_n];
    vec3 multicam_transf[] = 
    {
        /* pos,     rot */
        { 0, 10.0f, 0 }, {-89.9f /* 90.0 breaks idk y on new cglm*/, 0, 0.0f},
        { 0, 5.0f, -5.0f }, {-45.0f, 90.0f, 0},
        { -5.0f, 5.0f, 0 }, {-45.0f, 0, 0},
    };
    for(int i = 0; i < multicam_n; i++)
    {
        Camera c;
        memset(&c, 0, sizeof(c));
        dengioo_camera_setup(&c);
        dengioo_camera_set_rendermode(DENGIOO_CAMERA_RENDER_FOWARD, &c);
        if(i == 0)
            c.fov = 90.0f;
        dengioo_camera_resize(&c, c.render_width / 2, c.render_height / 2);
        dengiooscene_ecs_new_entity(&multicam[i]);
        memcpy(multicam[i]->transform.position, multicam_transf[i * 2], sizeof(vec3));
        memcpy(multicam[i]->transform.rotation, multicam_transf[i * 2 + 1], sizeof(vec3));
        dengiooscene_ecs_new_cameracomponent(&c, &multicam[i]->camera_component);
        multicam_c[i + 2] = &multicam[i]->camera_component->camera; 
        dengiooscene_add_entity(scene, multicam[i]);
    }

    static float fontsz=18.0f;
    dengioogui_set_font(NULL,fontsz,512);
    char fpsstr[30];

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    float viewportcol[4]={.0,.0,.0,1.};
    vec4 yellow = {1.0, 1.0, 0.0, 1.0};

    Texture cubemap;
    memset(&cubemap, 0, sizeof(Texture));
    cubemap.type = GL_UNSIGNED_BYTE;
    cubemap.filter_min = GL_LINEAR;
    cubemap.interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;

    dengioo_texture_gen(1, &cubemap);
    dengioo_texture_bind(GL_TEXTURE_CUBE_MAP, &cubemap);
    for(int i = 0; i < 6; i++)
    {
        snprintf(prtbf, prtbf_sz, "textures/cubemaps/sea/sea%d.jpg",
                 i + 1);
        if(!dengioo_load_asset(prtbf, &mem, &memsz))
        {
            dengiooutils_logging_log("ERROR::cant load %s", prtbf);
            return 1;
        }
        dengioo_texture_load_mem(mem, memsz, 0, &cubemap);
        cubemap.format = cubemap.channels == 3 ? GL_RGB : GL_RGBA;
        cubemap.internal_format = cubemap.format;
        dengioo_texture_data(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, &cubemap);
        dengioo_texture_free_data(&cubemap);
        free(mem);
    }
    dengioo_texture_set_params(GL_TEXTURE_CUBE_MAP, &cubemap);
    dengioo_texture_bind(GL_TEXTURE_CUBE_MAP, NULL);

    dengioo_material_set_texture(&cubemap, "cubemap", &skymat);

    dengiooscene_new_skybox(&cube, &skymat, &scene->skybox);

    int poly = 1;
    
    const char* clamp_handle_assets[2] =
    {
        "textures/2d/clamp.png",
        "textures/2d/handle.png",
    };
    Texture clamp_handle[2];
    memset(clamp_handle, 0, sizeof(clamp_handle));
    for(int i = 0; i < 2; i++)
    {
        dengioo_load_asset(clamp_handle_assets[i], &mem, &memsz);
        clamp_handle[i].interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;
        clamp_handle[i].auto_dataonload = 1;
        dengioo_texture_load_mem(mem, memsz, 1, &clamp_handle[i]);
        free(mem);
    }

    dengiooscene_queuer_state(scene, DENGIOOSCENE_QUEUER_STATE_RUNNING);

    dengiooscene_scripts_run(scene, DENGIOO_SCRIPT_FUNC_START);

    if(dumpscene)
        dengiooscene_dumphierachy_stdio(scene, stdout);
    else
        dengiooutils_logging_log("use -dumpscene to dump scene hiereachy to stdout");
    dengiooscene_set_debugaxis(scene, 1);
    dengiooscene_set_debuggrid(scene, 1);

    while (dengioo_update()) {
        /*glPolygonMode(GL_FRONT_AND_BACK, GL_LINE + poly);*/

        static double elapsed=9999.0;

        double delta = dengiooutils_timer_get_delta();
        double delta_s = delta / 1000.0;

        if(dengioo_input_get_key('H'))
            ent_dlight->transform.rotation[0] += delta_s * 45.0f;
        if(dengioo_input_get_key('J'))
            ent_dlight->transform.rotation[0] -= delta_s * 45.0f;

        if(dengioo_input_get_key('P'))
            ent_sLight->transform.rotation[1] += delta_s * 45.0f;

        if(dengioo_input_get_key_once('F'))
            poly = !poly;

        if(dengioo_input_get_key_once('1'))
        {
            activecam--;
            activecam = glm_clamp(activecam, 0, multicam_n + 1);
        }
        if(dengioo_input_get_key_once('2'))
        {
            activecam++;
            activecam = glm_clamp(activecam, 0, multicam_n + 1);
        }

        if(dengioo_input_get_key_once('G'))
        {
            if(glIsEnabled(GL_CULL_FACE))
                glDisable(GL_CULL_FACE);
            else
                glEnable(GL_CULL_FACE);
        }

        elapsed+=delta;
        if(elapsed>1000.0)
        {
            snprintf(fpsstr,sizeof (fpsstr),"FPS : %.1f (%.2fms)",1/delta*1000,delta);
            elapsed=0.0;
        }

        dengiooscene_update(scene);

        int vpx, vpy, vph, vpw;
        dengioo_viewport_get(&vpx, &vpy, &vpw, &vph);

        glClearColor(0.1,0.1,0.1,1.0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        /*glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);*/

        float maincamw = (vpw * 2.0f) / 3; 
        float maincamh = (vph * 2.0f) / 3;
        dengioogui_panel(0,0, maincamw, maincamh,&cam.framebuffer.color[0],NULL,viewportcol);
        static const char* camfmtstr = "Camera %d (fov:%.1f, w:%d, h:%d)";
        for(int i = 0; i < 3; i++)
        {
            Entity* e = multicam[i];
            CameraComponent* c = multicam[i]->camera_component;
            int availw = vpw - maincamw; 
            int availh = vph / 3; 
            dengioogui_panel(maincamw, i * availh, availw, availh,&c->camera.framebuffer.color[0],NULL,viewportcol);
            snprintf(prtbf, prtbf_sz, camfmtstr , i + 2, c->camera.fov, c->camera.render_width, c->camera.render_height);
            dengioogui_text(maincamw, i * availh + ( fontsz * 2), prtbf, NULL);
            snprintf(prtbf, prtbf_sz, "pos: %f %f %f",
                    e->transform.position[0], e->transform.position[1], e->transform.position[2]);
            dengioogui_text(maincamw, i * availh + ( fontsz * 1), prtbf, NULL);
            snprintf(prtbf, prtbf_sz, "rot: %f %f %f",
                    e->transform.rotation[0], e->transform.rotation[1], e->transform.rotation[2]);
            dengioogui_text(maincamw, i * availh , prtbf, NULL);
        }

        dengioogui_text(fontsz,fontsz,fpsstr, yellow);

        snprintf(prtbf, prtbf_sz, camfmtstr, 1, cam.fov, cam.render_width, cam.render_height);
        dengioogui_text(fontsz,2.0 * fontsz, prtbf, NULL);

        dengioogui_text(fontsz, maincamh - fontsz, "USE WASD (or joystick), EC TO MOVE DUCKAROO!", NULL);

        dengioogui_text(fontsz, maincamh - 2 * fontsz, "USE ZX TO ROTATE DUCKAROO!", NULL);

        snprintf(prtbf, prtbf_sz, "PRESS F TO SWITCH POLYGON MODE : %d", poly);
        dengioogui_text(fontsz, maincamh - 3 * fontsz, prtbf, NULL);

        snprintf(prtbf, prtbf_sz, "PRESS G TO SWITCH FACE CULLING (Note FPS change) : %d", (int)glIsEnabled(GL_CULL_FACE));
        dengioogui_text(fontsz, maincamh - 4 * fontsz, prtbf, NULL);

        dengioogui_text(fontsz, maincamh - 5 * fontsz, "PRESS T TO TAKE A \"SCREENSHOT\"", NULL);

        snprintf(prtbf, prtbf_sz, "PRESS 1/2 to select active camera for \"SCREENSHOT\". 0 is whole screen : %d", activecam);
        dengioogui_text(fontsz, maincamh - 6 * fontsz, prtbf, NULL);

        dengioogui_text(fontsz, maincamh - 7 * fontsz, "PRESS H/J TO ROTATE THE SUN", NULL);

        dengioogui_text(fontsz, maincamh - 8 * fontsz, "HOLD RMB AND MOVE MOUSE TO MOVE MAIN CAMERA. SCROLL TO ZOOM", NULL);

        dengioogui_panel(0, maincamh, vph - maincamh, vph - maincamh, &dLight.shadow.shadow_map.depth, NULL, GLM_VEC4_ONE);

        

        static SWInput_Joystick sw_js;
        vec2 input;
        int jsdim = vph / 4;
        float clamp_col[4] = {1, 1, 0, 1};
        float handle_col[4] = {0, 1, 1, 1};
        dengioo_input_swinput_joystick(
                vpw - (vpw / 3) - (vpw / 3 / 2), (vph / 3) / 2, 
                jsdim, 0, 
                &clamp_handle[0], clamp_col,
                &clamp_handle[1], handle_col,
                &input[0], &input[1], &sw_js);
        ent3->transform.position[0] += delta_s * input[0] * 4.0f;
        ent3->transform.position[2] -= delta_s * input[1] * 4.0f;

        if(dengioo_input_get_key_once('T'))
        {
            Texture rd;
            Camera* act = multicam_c[activecam];
            Framebuffer* actfb = &act->framebuffer;
            dengioo_texture_make_canreadback_color(act->render_width, act->render_height, &rd);
            if(!activecam)
                actfb = NULL;
            dengioo_framebuffer_readback(&rd, actfb);
            if(dengioo_texture_writeout("fb.jpg", 1, &rd))
                dengiooutils_os_dialog_messagebox( "screenshot successful","write to fb.jpg", 0);
            dengioo_texture_free_data(&rd);
        }
    }

    dengiooscene_destroy(scene);

    dengioo_material_destroy(&cube_mat);
    dengioo_material_destroy(&duck_mat);
    dengioo_material_destroy(&dft_mat);
    dengioo_material_destroy(&sep_planes_mat);
    dengioo_material_destroy(&skymat);

    dengioo_shader_destroy(&stdshdr);
    dengioo_shader_destroy(&dftshdr);

    free(duck);

//    if(child_sep)
//        free(child_sep);

    if(sep_planes)
        free(sep_planes);

    if(nsl)
        dengiooscript_nsl_free(nsl);



    return 0;
}

#ifndef DENGIOO_ANDROID
int main(int argc, char *argv[])
{

    DengiooInitOpts* opts = dengioo_init_get_opts();
    opts->window_title = "testdengioo-scene-ecs"; 
    dengioo_init();
    testdengioo_scece_ecs_main(argc, argv);
    dengioo_terminate();
}
#endif
