#include "dengioo/viewport.h"
#include "dengioo/loadgl.h" //glGet, glViewport

#include "dengioo-utils/debug.h"
void dengioo_viewport_get(int* x, int* y, int* width, int* height)
{
    DENGIOO_DEBUG_ENTER;

    int viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    DENGIOO_CHECKGL;

    if(x)
        *x = viewport[0];
    if(y)
        *y = viewport[1];
    if(width)
        *width = viewport[2];
    if(height)
        *height = viewport[3];

}

void dengioo_viewport_set(int x, int y, int width, int height)
{
    DENGIOO_DEBUG_ENTER;

    glViewport(x, y, width, height);
    DENGIOO_CHECKGL;
}
