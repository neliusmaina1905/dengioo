#include <dengioo/dengioo.h>
#include <dengioo-script/python/python.h>
int main(int argc, char *argv[])
{
    DengiooInitOpts* opts = dengioo_init_get_opts();
    opts->window_title = "testdengioo-script-python";
    dengioo_init();

    const char* script_file = "scripts/printmouse.py";
    File2Mem f2m;
    dengioo_load_asset(script_file, &f2m.mem, &f2m.size);

    Script printmouse;
    int compiled = dengiooscript_python_compile(f2m.mem, script_file, &printmouse);
    dengiooutils_filesys_file2mem_free(&f2m);

    /*
     * this script does not use ecs. so we just pass NULL to update() and start().
     * if we wanted, we'd create a dummy ecs object and ecs python object,
     * pull and push some data (this is actually how scene works by creating
     * a dummy object which pulls/pushes data. see assets/scripts/moveduck.py) :
     *
     * #include <dengioo-script/py_modules/scenemodule.h>
     * ...
     *
     * Entity* dummy_entitiy = dengiooscene_ecs_new_entity();
     * dengiooscene_ecs_set_entity_name(dummy_entitiy, "this is a dummy entity with a script attached");
     * PyObject* dummy_object = dengiooscript_pymod_scene_entity_new();
     * dengiooscript_pymod_scene_entity_pull(dummy_object, dummy_entitiy);
     * ...
     *
     * dengiooscript_python_call(<SCRIPT>, <FUNC>, dummy_object);
     * ...
     *
     * dengiooscene_ecs_destroy_entity(dummy_entitiy);
     *
     * ===============================================
     *
     * if its a scene, simply add the script with:
     * dengiooscene_ecs_add_script(<ENTITY>, <SCRIPT>);
     *
     * and its execute start and update and passes the
     * ecs python object as args once the scene object
     * is traversed
     *
     * see a complete example in tests/src/testdengioo-scene/scene-ecs.c
     */


    if(compiled)
        dengiooscript_python_call(&printmouse, DENGIOO_SCRIPT_FUNC_START, NULL);

    while (dengioo_update()) {
        if(compiled)
            dengiooscript_python_call(&printmouse, DENGIOO_SCRIPT_FUNC_UPDATE, NULL);
    }

    dengioo_terminate();
    return 0;
}
