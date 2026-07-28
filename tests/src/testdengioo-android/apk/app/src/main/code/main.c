#include <dengioo/dengioo.h>

typedef struct 
{
    int(*mainfun)(int,char**);
    void(*setwindowfun)(DengiooWindow*);
    int argc;
    char**argv;
}DengiooAndroidTest;


char* testdengioo_lighting_normalmap_argv[] = {
    "lighting_normalmap"
};
int testdengioo_lighting_normalmap(int argc, char **argv);

char* testdengioo_script_nslbullet_car_argv[] = 
{
    "nslbullet_car"
};
int testdengioo_script_nslbullet_car_main(int argc, char **argv);

char* testdengioo_scece_ecs_argv[] = 
{
    "scene_ecs"
};
int testdengioo_scece_ecs_main(int argc, char **argv);

char* testdengioo_lighting_standard_argv[] =
{
    "lighting_standard"
};
int testdengioo_lighting_standard(int argc, char** argv);
char* testdengioo_gui_textbench_argv[] =
{
    "gui_textbench"
};
int testdengioo_gui_textbench(int argc, char** argv);

void testdengioo_lighting_standard_setwindow(DengiooWindow*);

DengiooAndroidTest tests[] = 
{
    {
        testdengioo_lighting_normalmap,
        NULL,
        DENGIOO_ARY_SZ(testdengioo_lighting_normalmap_argv),
        testdengioo_lighting_normalmap_argv
    },
    {
        testdengioo_scece_ecs_main,
        NULL,
        DENGIOO_ARY_SZ(testdengioo_scece_ecs_argv),
        testdengioo_scece_ecs_argv
    },
    {
        testdengioo_script_nslbullet_car_main,
        NULL,
        DENGIOO_ARY_SZ(testdengioo_lighting_normalmap_argv),
        testdengioo_script_nslbullet_car_argv
    },
    {
        testdengioo_lighting_standard,
        testdengioo_lighting_standard_setwindow,
        DENGIOO_ARY_SZ(testdengioo_lighting_standard_argv),
        testdengioo_lighting_standard_argv
    },
    {
        testdengioo_gui_textbench,
        NULL,
        DENGIOO_ARY_SZ(testdengioo_gui_textbench_argv),
        testdengioo_gui_textbench_argv
    },
};

void android_main(struct android_app* app)
{

    int w, h;
    int status;
    size_t i;
    float fontsz;
    float btnwid;
    float btnhgt;
    float pad = 5.0f;
    DengiooInitOpts* initopts;

    dengiooutils_logging_log("DENGIOO_TESTS: begin!");

    dengiooutils_android_set_app(app);
    initopts = dengioo_init_get_opts();
    initopts->android_handlebackbutton = 1;
    dengioo_init();

    fontsz = dengioogui_get_fontsz();
    dengioo_viewport_get(NULL, NULL, &w, &h);    

    /*btnhgt = ((float)h - fontsz - pad) / (float)DENGIOO_ARY_SZ(tests);*/
    btnhgt = 100.0f;
    btnwid = w - fontsz;

    dengiooutils_logging_log("INFO:START MAIN LOOP");
    while(1)
    {
        if(app->destroyRequested)
        {
            dengiooutils_logging_log("destroyRequested=1, break while(1)");
            break;
        }

        /* since we handle back btn, we'll have to finish
         * manually
         */
        if(!dengioo_update())
            ANativeActivity_finish(app->activity);

        /* should probably use grid by finding 2 factors for all 
         * programs then dividing 
         * the elements then build grid, but one row will work for
         * now!
         */
        dengioogui_text(fontsz, h - fontsz, "DENGIOO TESTS. CLICK ANY TEST BELOW (press back to return here for tests that support it)", NULL);
        for(i = 0; i < DENGIOO_ARY_SZ(tests); i++)
        {
           if(dengioogui_button(fontsz,
                       h - fontsz - pad - btnhgt - (i * btnhgt) - (i * pad), 
                       btnwid, btnhgt, tests[i].argv[0], NULL))
           {
               if(tests[i].setwindowfun)
                   tests[i].setwindowfun(initopts->window);
               status = tests[i].mainfun(tests[i].argc, tests[i].argv);
               break;
           }
        }
    }
    dengioo_terminate();
    dengiooutils_logging_log("DENGIOO_TESTS: exited [%d]", status);
    return;
}
