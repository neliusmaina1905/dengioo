#include "dengioo/buffer.h"
#include "dengioo-utils/debug.h"

#include "dengioo/loadgl.h" //glGen,Bind,Data
void dengioo_buffer_gen(const size_t count, Buffer* buffers)
{
    DENGIOO_DEBUG_ENTER;

    for(size_t i = 0; i < count; i++)
    {glGenBuffers(1, &buffers[i].buffer_id); DENGIOO_CHECKGL;}
}

void dengioo_buffer_bind(const uint32_t target, const Buffer* buffer)
{
    DENGIOO_DEBUG_ENTER;

    if(buffer)
        glBindBuffer(target, buffer->buffer_id);
    else
        glBindBuffer(target, 0);

    DENGIOO_CHECKGL;
}

void dengioo_buffer_data(const uint32_t target, const Buffer* buffer)
{
    DENGIOO_DEBUG_ENTER;

    glBufferData(target, buffer->size, buffer->data, buffer->usage); DENGIOO_CHECKGL;
}

void dengioo_buffer_destroy(const size_t count, Buffer* buffers)
{
    DENGIOO_DEBUG_ENTER;

    for(size_t i = 0; i < count; i++)
    {glDeleteBuffers(1, &buffers[i].buffer_id); DENGIOO_CHECKGL;}
}
