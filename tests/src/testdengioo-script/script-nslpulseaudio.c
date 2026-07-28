#include <dengioo/dengioo.h>

int main(int argc, char *argv[])
{
    DengiooInitOpts* opts = dengioo_init_get_opts();
    opts->window_title = "testdengioo-script-nslpulseaudio";
    dengioo_init();

    NSL pa = dengiooscript_nsl_load("./nsl-pulseaudio.nsl");
    if(pa == NULL)
        return 1;

    Script simple;
    dengiooscript_nsl_get_script("simple", &simple, pa);

    if(dengiooscript_call(&simple, DENGIOO_SCRIPT_FUNC_START, argv[1]) != 0)
    {
        dengiooutils_logging_log("ERROR::Cannot init pulseaudio simple script");
        return 1;
    }

    //play whole ogg then exit
    while(dengioo_update())
    {
        if(dengiooscript_call(&simple, DENGIOO_SCRIPT_FUNC_UPDATE, NULL))
            break;
    }
    dengiooscript_call(&simple, DENGIOO_SCRIPT_FUNC_TERMINATE, NULL);
    dengioo_terminate();

    return 0;
}
