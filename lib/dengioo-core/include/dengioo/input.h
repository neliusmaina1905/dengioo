/*! \file input.h
 *  Get input values
 */

#ifndef INPUT_H
#define INPUT_H

#include "dengioo_config.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    DENGIOO_INPUT_MSEBTN_PRIMARY,
    DENGIOO_INPUT_MSEBTN_SECONDARY,
    DENGIOO_INPUT_MSEBTN_MIDDLE,

    DENGIOO_INPUT_MSEBTN_COUNT
}MouseButton;

typedef enum
{
    DENGIOO_INPUT_PAD0,
    DENGIOO_INPUT_PAD1,
    DENGIOO_INPUT_PAD2,
    DENGIOO_INPUT_PAD3,

    /* INTERNAL */
    DENGIOO_INPUT_PAD_COUNT,
}GamepadID;

typedef enum
{
    DENGIOO_INPUT_PAD_BUTTON_DPAD_UP,
    DENGIOO_INPUT_PAD_BUTTON_DPAD_DOWN,
    DENGIOO_INPUT_PAD_BUTTON_DPAD_LEFT,
    DENGIOO_INPUT_PAD_BUTTON_DPAD_RIGHT,
    DENGIOO_INPUT_PAD_BUTTON_START,
    DENGIOO_INPUT_PAD_BUTTON_BACK,
    DENGIOO_INPUT_PAD_BUTTON_LS,
    DENGIOO_INPUT_PAD_BUTTON_RS,
    DENGIOO_INPUT_PAD_BUTTON_LB,
    DENGIOO_INPUT_PAD_BUTTON_RB,
    DENGIOO_INPUT_PAD_BUTTON_A,
    DENGIOO_INPUT_PAD_BUTTON_B,
    DENGIOO_INPUT_PAD_BUTTON_X,
    DENGIOO_INPUT_PAD_BUTTON_Y,

    /* INTERNAL */
    DENGIOO_INPUT_PAD_BUTTON_COUNT,
}GamepadButton;

typedef enum
{
    DENGIOO_INPUT_PAD_AXIS_LT,
    DENGIOO_INPUT_PAD_AXIS_RT,
    DENGIOO_INPUT_PAD_AXIS_LX,
    DENGIOO_INPUT_PAD_AXIS_LY,
    DENGIOO_INPUT_PAD_AXIS_RX,
    DENGIOO_INPUT_PAD_AXIS_RY,

    /* INTERNAL */
    DENGIOO_INPUT_PAD_AXIS_COUNT
}GamepadAxis;

typedef struct
{
    float x;
    float y;
    int isdown;
    int oneshot;
}SoftInput;

typedef struct
{
    uint32_t button;     
    uint8_t oneshot; /*!< 1 = has been triggerd. always return 0 until 
                       its set to one again. it alleviates some race conditions
                       that may occur by ensuring one thread only sets oneshot, i.e
                       window thread only touches one shot when button is released
                       while main thread sets it when once*/
    uint8_t state; /*!< 1 = down, 0 = not. if you set to 0 also set
                        oneshot to 0 too othewise it won't work again */

}ButtonInfo;

typedef struct 
{
    int mouse_x; /*!< left to right of screen */
    int mouse_y; /*!< bottom to top of screen */
    int mouse_scroll_y; /*!< +1 wheel up, -1 wheel down */
    ButtonInfo mouse_btns[DENGIOO_INPUT_MSEBTN_COUNT];

    ButtonInfo keys[5];
    SoftInput touches[5];
}StandardInput;

/* usually you never need to set input source as this is done
 * by default when creating a native window. this is useful for embedding*/
void dengioo_input_set_input(StandardInput* input);

int dengioo_input_get_key_once(uint32_t key);

int dengioo_input_get_key(uint32_t key);

int dengioo_input_get_mousebtn_once(MouseButton btn);

int dengioo_input_get_mousebtn(MouseButton btn);

/* touches are grouped by tiny rectangles specified by width and height.
 * and originating from x and y
 *
 * it makes it eaiser to group them but beware of ghost touches
 * where two touches are very close and it counts, for example
 * when using get_touch_once. 
 *
 * get_touch_once should be only used when the rectangle won't overlap such as
 * in a touchscreen GUI. goes without saying overlapping GUI is a bad idea
 * and won't make the user angry :(
 *
 * tip: you can get touch with x and y = 0, screen width and height which may be useful
 * for rotation of a 3d camera
 */
int dengioo_input_get_touch(int x, int y, int width, int height);
int dengioo_input_get_touch_once(int x, int y, int width, int height);

//double dengioo_input_get_mousescroll_x();

double dengioo_input_get_mousescroll_y();

double dengioo_input_get_mousepos_x();

double dengioo_input_get_mousepos_y();

/* GAMEPAD. WORK IN PROGRESS... */

const char* dengioo_input_gamepad_get_name(GamepadID pad);

int dengioo_input_gamepad_get_isconnected(GamepadID pad);

int dengioo_input_gamepad_get_btn(GamepadID pad, GamepadButton btn);

int dengioo_input_gamepad_get_btn_once(GamepadID pad, GamepadButton btn);

float dengioo_input_gamepad_get_axis(GamepadID pad, GamepadAxis axis);

int dengioo_input_gamepad_vibration_set_basic(GamepadID pad, float leftmotor, float rightmotor);

const char* dengioo_input_gamepad_vibration_get_error();

#ifdef __cplusplus
}
#endif

#endif // INPUT_H
