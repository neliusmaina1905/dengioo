#include "dengioo/renderbuffer.h"
#include "dengioo/loadgl.h" //GL
#include "dengioo-utils/debug.h"
void dengioo_renderbuffer_gen(const size_t count, Renderbuffer* renderbuffers)
{
    DENGIOO_DEBUG_ENTER;

    for(size_t i = 0; i < count; i++)
    {
        if(glad_glGenRenderbuffers)
            glGenRenderbuffers(1, &renderbuffers->renderbuffer_id);
        else if(glad_glGenRenderbuffersEXT)
            glGenRenderbuffersEXT(1, &renderbuffers->renderbuffer_id);

        DENGIOO_CHECKGL;
    }
}

void dengioo_renderbuffer_destroy(const size_t count, Renderbuffer* renderbuffers)
{
    DENGIOO_DEBUG_ENTER;

    for(size_t i = 0; i < count; i++)
    {
        if(glad_glDeleteRenderbuffers)
            glDeleteRenderbuffers(1, &renderbuffers->renderbuffer_id);
        else if(glad_glDeleteRenderbuffersEXT)
            glDeleteRenderbuffersEXT(1, &renderbuffers->renderbuffer_id);

        DENGIOO_CHECKGL;
    }
}

void dengioo_renderbuffer_bind(const Renderbuffer* renderbuffer)
{
    DENGIOO_DEBUG_ENTER;

    uint32_t bind = 0;
    if(renderbuffer)
        bind = renderbuffer->renderbuffer_id;
    if(glad_glBindRenderbuffer)
        glBindRenderbuffer(GL_RENDERBUFFER, bind);
    else if(glad_glBindRenderbufferEXT)
        glBindRenderbufferEXT(GL_RENDERBUFFER, bind);

    DENGIOO_CHECKGL;
}

void dengioo_renderbuffer_data(const Renderbuffer* renderbuffer)
{
    DENGIOO_DEBUG_ENTER;

    if(glad_glRenderbufferStorage)
    {
        glRenderbufferStorage(GL_RENDERBUFFER, renderbuffer->format,
                              renderbuffer->width, renderbuffer->height);
    }else if(glad_glRenderbufferStorageEXT)
    {
        glRenderbufferStorageEXT(GL_RENDERBUFFER, renderbuffer->format,
                              renderbuffer->width, renderbuffer->height);
    }

    DENGIOO_CHECKGL;
}
