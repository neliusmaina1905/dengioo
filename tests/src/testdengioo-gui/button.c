#include <dengioo/window.h> //window_init, create
#include <dengioo/loadgl.h> //gl
#include <dengioo/input.h>//io

#include <dengioo-utils/logging.h>//log
#include <dengioo-utils/filesys.h> //f2m
#include <dengioo-utils/os.h> //fileopen

#include <dengioo-gui/gui.h>    //text

#include <stdio.h> //snprintf
#include <stdlib.h> //free
#include <string.h> //memset
float fontsz = 32.0;

int main(int argc, char** argv)
{
    DengiooWindow* window;
    if(!dengioo_window_init() || !(window=dengioo_window_create(1280, 720, "testdengioo-gui-button",NULL)))
    {
        dengiooutils_logging_log("ERROR::cannot create window\n");
        return 1;
    }
    dengioo_window_makecurrent(window);
    if(!dengioo_window_loadgl(window))
    {
        dengiooutils_logging_log("ERROR::cannot load gl!\n");
        return 1;
    }

    int w, h;
    dengioo_window_get_dim(window, &w, &h);
    dengiooutils_logging_log("INFO::init window %dx%d\n", w, h);

    dengiooutils_logging_log("INFO::GL : %s\n", glGetString(GL_VERSION));

    File2Mem fontmem;

    char* ttf = dengiooutils_os_dialog_fileopen("Select a .ttf font file");
    if(!ttf)
    {
        dengiooutils_logging_log("ERROR::no file selected");
        return 1;
    }

    dengiooutils_filesys_init();
    fontmem.file = ttf;
    dengiooutils_filesys_file2mem_load(&fontmem);
    free(ttf);
    if(!dengioogui_set_font(fontmem.mem, fontsz, 512))
        dengiooutils_logging_log("ERROR::cannot load font");

    if(!dengioogui_init())
        dengiooutils_logging_log("ERROR::init gui failed!");

    glEnable(GL_CULL_FACE );

    while(dengioo_window_isrunning(window))
    {
        glClearColor(0.1, 0.1, 0.1, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);

        char fontmsg[100];
        snprintf(fontmsg, sizeof(fontmsg), "Press Q or E to increase or decrease font size by +/- 1.0. Current : %.1f", fontsz);
        dengioo_window_get_dim(window, NULL, &h);
        dengioogui_text(10.0, h - 40.0, fontmsg, NULL);

        if(dengioo_input_get_key_once('Q'))
        {
            fontsz -= 1.0;
            dengioogui_set_font(fontmem.mem, fontsz, 512);
        }else if(dengioo_input_get_key_once('E')){
            fontsz += 1.0;
            dengioogui_set_font(fontmem.mem, fontsz, 512);
        }

        if(dengioogui_button(100.0, 100.0, 140.0, 50.0, "Click Here", NULL))
        {
            dengiooutils_logging_log("INFO::Clicked!");
            dengiooutils_os_dialog_messagebox("clicked button", "ok", 0);
        }
        float red[4] = {1.0, 0.0, 0.0, 0.4};
        if(dengioogui_button(300.0, 100.0, 200.0, 50.0, "Don't click me!", red))
        {
            dengiooutils_logging_log("ERROR::Don't click me!!");
        }

        dengioo_window_swapbuffers(window);
        dengioo_window_poll(window);
    }

    dengioogui_terminate();
    dengiooutils_filesys_file2mem_free(&fontmem);

    dengiooutils_filesys_terminate();
    dengioo_window_destroy(window);
    dengioo_window_terminate();
    return 0;
}
