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
    if(!dengioo_window_init() || !(window=dengioo_window_create(1280, 720, "testdengioo-gui-panel",NULL)))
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

    dengiooutils_filesys_init();
    dengiooutils_logging_log("INFO::GL : %s\n", glGetString(GL_VERSION));
    File2Mem fontmem;

    char* ttf = dengiooutils_os_dialog_fileopen("Select a .ttf font file");
    if(!ttf)
    {
        dengiooutils_logging_log("ERROR::no file selected");
        return 1;
    }
    fontmem.file = ttf;
    dengiooutils_filesys_file2mem_load(&fontmem);
    free(ttf);
    if(!dengioogui_set_font(fontmem.mem, fontsz, 512))
        dengiooutils_logging_log("ERROR::cannot load font");

    if(!dengioogui_init())
        dengiooutils_logging_log("ERROR::init gui failed!");

    glEnable(GL_CULL_FACE );
    //glEnable(GL_DEPTH_TEST);

    char* paneltex = dengiooutils_os_dialog_fileopen("Choose a 3 or 4 channel image...");
    if(!paneltex)
    {
        dengiooutils_logging_log("ERROR::no file selected");
        return 1;
    }

    Texture texture;
    memset(&texture, 0, sizeof(Texture));
    texture.interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;
    dengioo_texture_load_file(paneltex, 1, &texture);
    free(paneltex);
    uint32_t fmt = texture.channels == 3 ? GL_RGB : GL_RGBA;
    texture.internal_format = fmt;
    texture.format = fmt;
    texture.type = GL_UNSIGNED_BYTE;
    texture.filter_min=GL_LINEAR;

    dengioo_texture_gen(1, &texture);
    //Dont unbind
    dengioo_texture_bind(GL_TEXTURE_2D, &texture);
    dengioo_texture_data(GL_TEXTURE_2D, &texture);
    dengioo_texture_set_params(GL_TEXTURE_2D, &texture);
    dengioo_texture_bind(GL_TEXTURE_2D, NULL);
    dengioo_texture_free_data(&texture);

    while(dengioo_window_isrunning(window))
    {
        glClearColor(0.1, 0.1, 0.1, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);

        float panel_col[4] = {0.4f, 0.2f, 0.6f, .25f};
        dengioogui_panel(100.0, 100.0 + (fontsz / 2), 400.0, (3*fontsz) + (fontsz / 2), NULL, NULL, panel_col);

        float yellow[] = {1.0, 1.0, 0.0, 1.0};
        dengioogui_text(100.0 + (fontsz / 4), 100.0 + fontsz, "Text in a Panel", NULL);

        dengioogui_text(100.0 + (fontsz / 4), 100.0 + (2*fontsz), "Colored Text in a Panel", yellow);

        float red_trans[] = {1.0, 0.0, 0.0, 0.6};
        dengioogui_text(100.0 + (fontsz / 4), 100.0 + (3*fontsz), "Colored Transparent Text in a Panel", red_trans);

        dengioogui_panel(450.0, 450.0 + (fontsz / 2) , 300.0, fontsz + (fontsz / 2), &texture, NULL, NULL);
        dengioogui_text(450.0 + (fontsz / 4), 450.0 + fontsz, "This panel has a texture", NULL);
        int h;
        dengioo_window_get_dim(window, NULL, &h);

        char fontmsg[100];
        snprintf(fontmsg, sizeof(fontmsg), "Press Q or E to increase or decrease font size by +/- 1.0. Current : %.1f. Panels are also scaled", fontsz);

        dengioogui_text(10.0, h - 40.0, fontmsg, NULL);

        if(dengioo_input_get_key_once('Q'))
        {
            fontsz -= 1.0;
            dengioogui_set_font(fontmem.mem, fontsz, 512);
        }else if(dengioo_input_get_key_once('E')){
            fontsz += 1.0;
            dengioogui_set_font(fontmem.mem, fontsz, 512);
        }


        dengioo_window_swapbuffers(window);
        dengioo_window_poll(window);
    }

    dengioogui_terminate();
    dengiooutils_filesys_terminate();
    dengiooutils_filesys_file2mem_free(&fontmem);
    dengioo_window_destroy(window);
    dengioo_window_terminate();
    return 0;
}
