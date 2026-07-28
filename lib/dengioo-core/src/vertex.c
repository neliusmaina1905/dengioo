#include "dengioo/vertex.h"

#include "dengioo/loadgl.h"
#include "dengioo-utils/debug.h"
void dengioo_vertex_attribute_setup(const VertexAttribute* attribute)
{
    DENGIOO_DEBUG_ENTER;

    glVertexAttribPointer(attribute->index,
                           attribute->size,
                           attribute->type,
                           attribute->normalize,
                           attribute->stride,
                           attribute->ptr);
    DENGIOO_CHECKGL;
}

void dengioo_vertex_attribute_enable(const VertexAttribute* attribute)
{
    DENGIOO_DEBUG_ENTER;

    glEnableVertexAttribArray(attribute->index); DENGIOO_CHECKGL;
}

void dengioo_vertex_attribute_indexfromshader(const Shader* shader, VertexAttribute* attribute, const char* attribute_name)
{
    DENGIOO_DEBUG_ENTER;

    int location = glGetAttribLocation(shader->program_id, attribute_name); DENGIOO_CHECKGL;
    attribute->index = location;
}
