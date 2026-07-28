#include <dengioo/dengioo.h>

int main(int argc, char *argv[])
{
    DengiooInitOpts* opts = dengioo_init_get_opts();
    opts->window_title = "testdengioo-script-nslbullet";
    dengioo_init();

    NSL nsl = dengiooscript_nsl_load("./nsl-bulletphysics.nsl");
    if(!nsl)
        return -1;

    Script basic_world;
    dengiooscript_nsl_get_script("basic_world", &basic_world, nsl);

    //manually call start to create world
    dengiooscript_call(&basic_world, DENGIOO_SCRIPT_FUNC_START, NULL);

    /*
     * this script(plugin) uses bulletphysics to move an entity object.
     *
     * Notice how NSL enables C and C++ to communicate with the engine
     *
     * Build as shared to avoid link errors
     *
     * NSL can also access anything in the eco-system and is more powerful than regular
     * python
     */

    while (dengioo_update()) {
        //stepSimulation
        dengiooscript_call(&basic_world, DENGIOO_SCRIPT_FUNC_UPDATE, NULL);
    }
    //destroy world
    dengiooscript_call(&basic_world, DENGIOO_SCRIPT_FUNC_TERMINATE, NULL);
    dengiooscript_nsl_free(nsl);

    dengioo_terminate();
    return 0;
}
