#include <stdio.h>
#include <stdlib.h>

#include <dengioo/window.h>

int main()
{
    if(!dengioo_window_init())
    {
        printf("cannot create init window!\n");
        return 1;
    }
    DengiooWindow* window = dengioo_window_create(1280, 720, "testdengioo-window-basic", NULL);
    if(!window)
    {
        printf("cannot create create window!\n");
        return 1;
    }
    int w, h;
    dengioo_window_get_dim(window, &w, &h);
    printf("init window %dx%d\n", w, h);

    while(dengioo_window_isrunning(window))
    {
        dengioo_window_poll(window);
        dengioo_window_swapbuffers(window);
    }

    dengioo_window_terminate();

    return 0;
}
