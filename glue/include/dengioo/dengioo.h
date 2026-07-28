#ifndef DENGIOO_H
#define DENGIOO_H

#include <string.h> //memset

/*
 * Includes all the stuff we'd expect to use
 */

#include <dengioo/window.h>
#include <dengioo/input.h>
#include <dengioo/primitive.h>
#include <dengioo/material.h>
#include <dengioo/lighting.h>
#include <dengioo/draw.h>
#include <dengioo/loadgl.h>
#include <dengioo/viewport.h>
#include <dengioo/entrygl.h>

#include <dengioo-utils/macros.h>
#include <dengioo-utils/logging.h>
#include <dengioo-utils/filesys.h>
#include <dengioo-utils/debug.h>
#include <dengioo-utils/os.h>
#include <dengioo-utils/rng.h>
#include <dengioo-utils/timer.h>
#include <dengioo-utils/confserialize.h>
#include <dengioo-utils/zipread.h>
#include <dengioo-utils/types.h>
#include <dengioo-utils/assets.h>
#ifdef DENGIOO_ANDROID
#include <dengioo-utils/platform/android.h>
#endif

#include <dengioo-gui/gui.h>

#include <dengioo-model/model.h>

#include <dengioo-scene/scene.h>

#include <dengioo-script/script.h>
#ifdef DENGIOO_SCRIPTING_PYTHON
#include <dengioo-script/python/python.h>
#endif

typedef struct
{
    DengiooWindow* window;
    int window_width;
    int window_height;
    const char* window_title;
    int window_msaa;
    int window_createnative;
    int window_swapinterval;

    int gl_max;
    int gl_min;
    int gl_core;
    int gl_loaddefault;

    int enable_depth;
    int enable_backfaceculling;

    float font_size;
    int font_bitmapsize;

    int gui_subdata;

    int cache_textures;
    int cache_shaders;

    int enable_logthread;

    int android_handlebackbutton;
}DengiooInitOpts;


typedef struct
{
    int isdown, snap_x, snap_y;
    int isregion_ondown;
}SWInput_Joystick;


#ifdef __cplusplus
extern "C" {
#endif

const char* dengioo_get_license();
DengiooInitOpts* dengioo_init_get_opts();
int dengioo_init();
void dengioo_terminate();
int dengioo_update();
/*!
 * \brief load asset to memory. mem is heap allocated, so free when done
 * \param path path to asset in android apk or file system or assetdir
 * \param mem destination of loaded asset in memory
 * \param length optional destination length of memory block 
 * \return 0 on error, else success
 */
int dengioo_load_asset(const char* path, void** mem, size_t* length);

/*!
 * \brief software input joystick 
 * \param x x screen coordinate
 * \param y y screen coordinate
 * \param dim width and height of joystick. it must be a square after all
 * \param snap_lim if > 0, allows the joystick to snap if input is around x and y around the limit region specified
 * \param clamp a texture for the clamp limiting the handle. usually a hollow circle
 * \param handle a texture for the handle which user operates. usually a filled circle
 * \param outx outputs -1 and 1 with how much of the handle has deviated from centre of clamp in x axis
 * \param outy outputs -1 and 1 with how much of the handle has deviated from centre of clamp in x axis
 * \param store static private datastore which should be init to 0 with memset
 */
void dengioo_input_swinput_joystick(
        int x, int y, int dim, 
        int snap_lim,
        Texture* clamp, float* clamp_color_vec4,
        Texture* handle, float* handle_color_vec4, 
        float* outx, float* outy,
        SWInput_Joystick* joystick);

#ifdef __cplusplus
}
#endif
#endif // DENGIOO_H
