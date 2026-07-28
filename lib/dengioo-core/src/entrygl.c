#include "dengioo/entrygl.h"
#include "dengioo/loadgl.h"
#include "dengioo-utils/logging.h"
#include "dengioo-utils/debug.h"

/* entrygl want needs making of more (unecessary)
 * calls to driver. use only when embedding */
int entrygl = 0;

void dengioo_entrygl_set_enabled(int state)
{
    entrygl = state;
}

int dengioo_entrygl_get_enabled()
{
    return entrygl;
}

void dengioo_entrygl_texture(uint32_t target, Texture* texture)
{
    DENGIOO_DEBUG_ENTER;

    if(target == GL_TEXTURE_2D)
        glGetIntegerv(GL_TEXTURE_BINDING_2D, (int*) &texture->texture_id);
    else if(target == GL_TEXTURE_CUBE_MAP)
        glGetIntegerv(GL_TEXTURE_BINDING_CUBE_MAP, (int*) &texture->texture_id);
    else
        dengiooutils_logging_log("ERROR::ENTRY_GL : invalid texture target");

    DENGIOO_CHECKGL;
}

void dengioo_entrygl_texture_active(int* active)
{
    DENGIOO_DEBUG_ENTER;

    glGetIntegerv(GL_ACTIVE_TEXTURE, active);

    DENGIOO_CHECKGL;
}

void dengioo_entrygl_framebuffer(const uint32_t target, Framebuffer* framebuffer)
{
    DENGIOO_DEBUG_ENTER;

    if(target == GL_FRAMEBUFFER)
        glGetIntegerv(GL_FRAMEBUFFER_BINDING, (int*) &framebuffer->framebuffer_id);
    else if(target == GL_DRAW_FRAMEBUFFER)
        glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, (int*) &framebuffer->framebuffer_id);
    else if(target == GL_READ_FRAMEBUFFER)
        glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, (int*) &framebuffer->framebuffer_id);
    else
        dengiooutils_logging_log("ERROR::ENTRY_GL : invalid framebuffer target");

    DENGIOO_CHECKGL;
}

void dengioo_entrygl_buffer(const uint32_t target, Buffer* buffer)
{
    DENGIOO_DEBUG_ENTER;

    if(target == GL_ARRAY_BUFFER)
        glGetIntegerv(GL_ARRAY_BUFFER_BINDING, (int*) &buffer->buffer_id);
    else if(target == GL_ELEMENT_ARRAY_BUFFER)
        glGetIntegerv(GL_ELEMENT_ARRAY_BUFFER_BINDING, (int*) &buffer->buffer_id);
    else if(target == GL_UNIFORM_BUFFER)
        glGetIntegerv(GL_UNIFORM_BUFFER_BINDING, (int*) &buffer->buffer_id);
    else
        dengiooutils_logging_log("ERROR::ENTRY_GL : invalid buffer target");

    DENGIOO_CHECKGL;
}

void dengioo_entrygl_vao(VAO* vao)
{
    DENGIOO_DEBUG_ENTER;
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, (int*) &vao->vao);
    DENGIOO_CHECKGL;
}

void dengioo_entrygl_shader(Shader* shader)
{
    DENGIOO_DEBUG_ENTER;
    glGetIntegerv(GL_CURRENT_PROGRAM, (int*) &shader->program_id);

    DENGIOO_CHECKGL;
}
