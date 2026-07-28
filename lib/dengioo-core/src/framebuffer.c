#include "dengioo/framebuffer.h"

#include "dengioo-utils/logging.h"
#include "dengioo-utils/debug.h"

#include "dengioo/loadgl.h"

#include <string.h> //memset
void dengioo_framebuffer_gen(const size_t count, Framebuffer* framebuffers)
{
    DENGIOO_DEBUG_ENTER;

    for(size_t i = 0; i < count; i++)
    {
        memset(&framebuffers[i], 0, sizeof(Framebuffer));
#ifdef DENGIOO_GL_GLAD
        if(glad_glGenFramebuffers)
            glGenFramebuffers(1, &framebuffers[i].framebuffer_id);
        else if(glad_glGenFramebuffersEXT)
            glGenFramebuffersEXT(1, &framebuffers[i].framebuffer_id);
#endif
        DENGIOO_CHECKGL;
    }
}

void dengioo_framebuffer_bind(uint32_t target, const Framebuffer* framebuffer)
{
    DENGIOO_DEBUG_ENTER;

    uint32_t fb = 0;
    if(framebuffer)
        fb = framebuffer->framebuffer_id;
#ifdef DENGIOO_GL_GLAD
    if(glad_glBindFramebuffer)
        glBindFramebuffer(target, fb);
    else if(glad_glBindFramebufferEXT)
        glBindFramebufferEXT(target, fb);
#endif
    DENGIOO_CHECKGL;
}

void dengioo_framebuffer_attach(FramebufferAttachmentType attachment, Texture* texture, Framebuffer* framebuffer)
{
    DENGIOO_DEBUG_ENTER;

    //Guard against this dangerous call
    //on GL/ES 3.2+
    #ifdef DENGIOO_GL_GLAD
    if(!glad_glFramebufferTexture)
    {
        dengiooutils_logging_log("WARNING::FRAMEBUFFER::3D cubemap not attached coz glFramebufferTexture was not loaded");
        return;
    }

    GLenum attach = GL_COLOR_ATTACHMENT0 + framebuffer->n_color;
    if(attachment == DENGIOO_FRAMEBUFFER_DEPTH)
        attach = GL_DEPTH_ATTACHMENT;
    else if (attachment == DENGIOO_FRAMEBUFFER_STENCIL)
        attach = GL_STENCIL_ATTACHMENT;

    if(glad_glFramebufferTexture)
        glFramebufferTexture(GL_FRAMEBUFFER, attach, texture->texture_id, 0);

    if(!DENGIOO_CHECKGL)
    {
        if(attachment == DENGIOO_FRAMEBUFFER_DEPTH)
        {framebuffer->depth = *texture;}
        else if(attachment == DENGIOO_FRAMEBUFFER_STENCIL)
        {framebuffer->stencil = *texture;}
        else if(attachment == DENGIOO_FRAMEBUFFER_COLOR)
        {
            framebuffer->color[framebuffer->n_color] = *texture;
            framebuffer->n_color++;
        }
    }

    #endif
}

void dengioo_framebuffer_attach2D(FramebufferAttachmentType attachment, Texture* texture, Framebuffer* framebuffer)
{
    DENGIOO_DEBUG_ENTER;

    GLenum attach = GL_COLOR_ATTACHMENT0 + framebuffer->n_color;
    if(attachment == DENGIOO_FRAMEBUFFER_DEPTH)
        attach = GL_DEPTH_ATTACHMENT;
    else if (attachment == DENGIOO_FRAMEBUFFER_STENCIL)
        attach = GL_STENCIL_ATTACHMENT;

    //on GL 3.0 / ES 2.0+, or with ext GL_EXT/ARB_framebuffer_object for < 3.0
#ifdef DENGIOO_GL_GLAD
    if(glad_glFramebufferTexture2D)
        glFramebufferTexture2D(GL_FRAMEBUFFER, attach, GL_TEXTURE_2D, texture->texture_id, 0);
    else if (glad_glFramebufferTexture2DEXT)
        glFramebufferTexture2DEXT(GL_FRAMEBUFFER, attach, GL_TEXTURE_2D, texture->texture_id, 0);
    else
        dengiooutils_logging_log("WARNING::Unable to find suitable glFramebufferTexture2D");
#endif

    if(!DENGIOO_CHECKGL)
    {
        if(attachment == DENGIOO_FRAMEBUFFER_DEPTH)
        {framebuffer->depth = *texture;}
        else if(attachment == DENGIOO_FRAMEBUFFER_STENCIL)
        {framebuffer->stencil = *texture;}
        else if(attachment == DENGIOO_FRAMEBUFFER_COLOR)
        {
            framebuffer->color[framebuffer->n_color] = *texture;
            framebuffer->n_color++;
        }
    }
}

void dengioo_framebuffer_attachRB(FramebufferAttachmentType attachment, Renderbuffer* renderbuffer, Framebuffer* framebuffer)
{
    DENGIOO_DEBUG_ENTER;

    GLenum attach = GL_COLOR_ATTACHMENT0 + framebuffer->n_color;
    if(attachment == DENGIOO_FRAMEBUFFER_DEPTH)
        attach = GL_DEPTH_ATTACHMENT;
    else if (attachment == DENGIOO_FRAMEBUFFER_STENCIL)
        attach = GL_STENCIL_ATTACHMENT;

#ifdef DENGIOO_GL_GLAD
    if(glad_glFramebufferRenderbuffer)
    {
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, attach,
                                  GL_RENDERBUFFER, renderbuffer->renderbuffer_id);
    }else if(glad_glFramebufferRenderbufferEXT)
    {
        glFramebufferRenderbufferEXT(GL_FRAMEBUFFER, attach,
                                  GL_RENDERBUFFER, renderbuffer->renderbuffer_id);
    }
    DENGIOO_CHECKGL;
#endif
}

void dengioo_framebuffer_readback(Texture* dest, const Framebuffer* framebuffer)
{
    DENGIOO_DEBUG_ENTER;

    dengioo_framebuffer_bind(GL_FRAMEBUFFER, framebuffer);
    glReadPixels(0, 0, dest->width, dest->height, dest->format, dest->type, dest->data);
    glFinish();
    DENGIOO_CHECKGL;
    dengioo_framebuffer_bind(GL_FRAMEBUFFER, NULL);
}

void dengioo_framebuffer_get_clearcolor(float* r, float* g, float* b, float* a)
{
    DENGIOO_DEBUG_ENTER;

    float orig_clear[4];
    glGetFloatv(GL_COLOR_CLEAR_VALUE, orig_clear);
    DENGIOO_CHECKGL;
    if(r)
        *r = orig_clear[0];
    if(g)
        *g = orig_clear[1];
    if(b)
        *b = orig_clear[2];
    if(a)
        *a = orig_clear[3];
}
