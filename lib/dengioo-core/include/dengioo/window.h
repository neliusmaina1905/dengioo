/*!
 * \file window.h
 * Execute window operations
 */

#ifndef WINDOW_H
#define WINDOW_H

#include "dengioo_config.h" //DENGIOO_WIN_, DENGIOO_GL_
#include "dengioo/input.h"

typedef enum
{
    DENGIOO_CONTEXT_TYPE_GLX = 1,
    DENGIOO_CONTEXT_TYPE_WGL,
    DENGIOO_CONTEXT_TYPE_EGL
}ContextType;

#define DENGIOO_WINDOW_CURRENT dengioo_window_get_current()


typedef struct DengiooWindow DengiooWindow;

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

int dengioo_window_init();

void dengioo_window_terminate();

void dengioo_window_request_GL(int gl_major, int gl_minor, int gl_core);

void dengioo_window_request_MSAA(int samples);

void dengioo_window_request_defaultall();

void dengioo_window_request_context(ContextType type);

DengiooWindow* dengioo_window_create(int width, int height, const char* title, const DengiooWindow* share);

void dengioo_window_destroy(DengiooWindow* window);

void dengioo_window_get_dim(DengiooWindow* window, int* width, int* height);

int dengioo_window_poll(DengiooWindow* window);

void dengioo_window_swapbuffers(DengiooWindow* window);

int dengioo_window_isrunning(DengiooWindow* window);

int dengioo_window_loadgl(DengiooWindow* window);

int dengioo_window_makecurrent(DengiooWindow* window);

DengiooWindow* dengioo_window_get_current();

int dengioo_window_set_swapinterval(DengiooWindow* window, int interval);

void* dengioo_window_get_proc(const char* name);

int dengioo_window_resize(DengiooWindow* window, int width, int height);

void dengioo_window_set_fullscreen(DengiooWindow* window, int state);

int dengioo_window_set_position(DengiooWindow* window, int x, int y);

StandardInput* dengioo_window_get_input(DengiooWindow* window);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // WINDOW_H



