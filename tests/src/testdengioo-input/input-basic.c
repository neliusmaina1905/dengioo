#include <stdio.h>

#include <dengioo/window.h>
#include <dengioo/loadgl.h>

#include <dengioo/input.h>

int padhint;
int main()
{
    if(!dengioo_window_init())
    {
        printf("cannot create init window!\n");
        return 1;
    }
    DengiooWindow* window = dengioo_window_create(1280, 720, "testdengioo-input-basic", NULL);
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

    printf("GL : %s\n", glGetString(GL_VERSION));
    printf("mouse mouse around to change color based on position\n");
    printf("press w, x, lmb or rmb\n");
    printf("drag scroll wheel\n");

    while(dengioo_window_isrunning(window))
    {
        if(dengioo_input_gamepad_get_isconnected(DENGIOO_INPUT_PAD0) && !padhint)
        {
            printf("connected : %s\n", dengioo_input_gamepad_get_name(DENGIOO_INPUT_PAD0));
            printf("hold left trigger and right trigger to print their values and control vibration\n");
            padhint = 1;
        }

        //most important function
        dengioo_window_poll(window);

        double mousex = dengioo_input_get_mousepos_x();
        double mousey = dengioo_input_get_mousepos_y();

        glClearColor(mousex / 1280.0, mousey / 720.0, 1.0, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);

        dengioo_window_swapbuffers(window);

        if(dengioo_input_get_key('X'))
        {
            printf("pressing x\n");
        }

        if(dengioo_input_get_key_once('W'))
        {
            printf("pressed w once\n");
        }

        double scrolly = dengioo_input_get_mousescroll_y();

        if(scrolly)
            printf("scrolling y %f\n", scrolly);

        if(dengioo_input_get_mousebtn(DENGIOO_INPUT_MSEBTN_PRIMARY))
            printf("pressing lmb\n");

        if(dengioo_input_get_mousebtn_once(DENGIOO_INPUT_MSEBTN_SECONDARY))
            printf("pressing rmb once\n");

        if(dengioo_input_gamepad_get_isconnected(DENGIOO_INPUT_PAD0))
        {
            if(dengioo_input_gamepad_get_btn(DENGIOO_INPUT_PAD0, DENGIOO_INPUT_PAD_BUTTON_A))
            {
                printf("pressing gamepad btn (A)\n");
            }

            if(dengioo_input_gamepad_get_btn_once(DENGIOO_INPUT_PAD0, DENGIOO_INPUT_PAD_BUTTON_B))
                printf("pressing B once\n");

            //4 = lt, 5 = rt
            float lt = dengioo_input_gamepad_get_axis(DENGIOO_INPUT_PAD0, DENGIOO_INPUT_PAD_AXIS_LT);
            float rt = dengioo_input_gamepad_get_axis(DENGIOO_INPUT_PAD0, DENGIOO_INPUT_PAD_AXIS_RT);
            if(lt > 0.0f || rt > 0.0f)
            {
                printf("LT : %f, RT : %f\n", lt, rt);
                dengioo_input_gamepad_vibration_set_basic(DENGIOO_INPUT_PAD0, lt, rt);
            }else{
                dengioo_input_gamepad_vibration_set_basic(DENGIOO_INPUT_PAD0, 0.0f, 0.0f);
            }
        }
    }

    dengioo_window_terminate();


    printf("Hello world!\n");
    return 0;
}
