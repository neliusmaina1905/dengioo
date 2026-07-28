#include <stddef.h>

#include <dengioo/window.h>
#include <dengioo/loadgl.h>

#include <dengioo-utils/logging.h>

#include <dengioo-gui/gui.h>
#include <dengioo-gui/embfonts.h>

int main(int argc, char *argv[])
{
    dengioo_window_init();

    DengiooWindow* shared = dengioo_window_create(320, 180, "Shared", NULL);
    DengiooWindow* win1 = dengioo_window_create(320, 180, "win1", shared);
    DengiooWindow* win2 = dengioo_window_create(320, 180, "win2", shared);

    dengioo_window_set_position(shared, 0, 0);
    dengioo_window_set_position(win1, 320, 0);
    dengioo_window_set_position(win2, 320 * 2, 0);

    dengioo_window_makecurrent(shared);
    dengioo_window_loadgl(shared);

    dengiooutils_logging_log("INFO::GL: %s", glGetString(GL_VERSION));

    dengioogui_init();
    dengioogui_set_font(OpenSans_Light_ttf, 32.0, 512);

    while (dengioo_window_isrunning(shared)) {
        dengioo_window_poll(shared);

        dengioo_window_makecurrent(shared);
        glClearColor(0.5, 0.0, 0.0, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);
        dengioogui_text(0, 0, "Text in Shared", NULL);
        dengioo_window_swapbuffers(shared);

        dengioo_window_makecurrent(win1);
        glClearColor(0.0, 0.5, 0.0, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);
        dengioogui_text(0, 0, "Text in Win1", NULL);
        dengioo_window_swapbuffers(win1);

        dengioo_window_makecurrent(win2);
        glClearColor(0.0, 0.0, 0.5, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);
        dengioogui_text(0, 0, "Text in Win2", NULL);
        dengioo_window_swapbuffers(win2);
    }
    dengioo_window_destroy(shared);
    dengioo_window_destroy(win1);
    dengioo_window_destroy(win2);

    dengioo_window_terminate();

    return 0;
}
