#include <dengioo/dengioo.h>
int main(int argc, char *argv[])
{
    DengiooInitOpts* opts = dengioo_init_get_opts();
    opts->window_title = "testdengioo-script-nsl";
    dengioo_init();

    NSL nsl = dengiooscript_nsl_load("./nsl-test.nsl");
    if(!nsl)
        return -1;

    const size_t prtbf_sz = 2048;
    char* prtbf = malloc(prtbf_sz);

    Script printmouse;
    int get = dengiooscript_nsl_get_script("printmouse", &printmouse, nsl);

    /*
     * this script(plugin) does not use ecs. so we just pass NULL to update() and start().
     *
     * NSL loads symbols in the library in the form of <script>_update and <script>_start
     *
     * Build as shared to avoid link errors
     *
     * NSL can also access anything in the eco-system and is more powerful than regular
     * python
     */

    if(get)
        dengiooscript_call(&printmouse, DENGIOO_SCRIPT_FUNC_START, NULL);

    while (dengioo_update()) {
        if(get)
            dengiooscript_call(&printmouse, DENGIOO_SCRIPT_FUNC_UPDATE, NULL);
    }
    free(prtbf);
    dengiooscript_nsl_free(nsl);

    dengioo_terminate();
    return 0;
}
