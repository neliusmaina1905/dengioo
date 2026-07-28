#include <dengioo/dengioo.h>

int testdengioo_script_nslbullet_car_main(int argc, char **argv)
{
    NSL nsl;
    nsl = dengiooscript_nsl_load("nsl-bulletphysics-car.nsl");
    if(!nsl)
        return -1;
    Script car_world;
    dengiooscript_nsl_get_script("car_world", &car_world, nsl);
    //manually call start to create world
    dengiooscript_call(&car_world, DENGIOO_SCRIPT_FUNC_START, NULL);
    
    while (dengioo_update()) {
        //stepSimulation
        dengiooscript_call(&car_world, DENGIOO_SCRIPT_FUNC_UPDATE, NULL);
    }
    //destroy world
    dengiooscript_call(&car_world, DENGIOO_SCRIPT_FUNC_TERMINATE, NULL);
    dengiooscript_nsl_free(nsl);

    return 0;
}

#ifndef DENGIOO_ANDROID
int main(int argc, char** argv)
{
    DengiooInitOpts* opts = dengioo_init_get_opts();
    opts->window_title = "testdengioo-script-nslbullet-car";
    dengioo_init();
    int ret = testdengioo_script_nslbullet_car_main(argc, argv);
    dengioo_terminate();
    return ret;
}
#endif
