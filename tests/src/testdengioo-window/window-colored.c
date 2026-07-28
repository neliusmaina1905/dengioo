#include <stdio.h>

#include <dengioo/window.h>
#include <dengioo/loadgl.h>
#include <dengioo/input.h>

int main()
{
    if(!dengioo_window_init())
    {
        printf("cannot create init window!\n");
        return 1;
    }

    DengiooWindow* window = dengioo_window_create(1280, 720, "testdengioo-window-colored", NULL);
    if(!window)
    {
        printf("cannot create create window!\n");
        return 1;
    }
    if(!dengioo_window_makecurrent(window))
    {
        printf("cannot create makecurrent window!\n");
        return 1;
    }

    if(!dengioo_window_loadgl(window))
    {
        printf("cannot loadgl window!\n");
        return 1;
    }

    int w, h;
    dengioo_window_get_dim(window, &w, &h);
    printf("init window %dx%d\n", w, h);

    //use fullscreen
    dengioo_window_set_fullscreen(window, 1);

    printf("GL : %s\n", glGetString(GL_VERSION));

    while(dengioo_window_isrunning(window))
    {
        glClearColor(1.0, 0.5, 0.3, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);

        dengioo_window_swapbuffers(window);
        dengioo_window_poll(window);
    }

    dengioo_window_terminate();
    return 0;
}
