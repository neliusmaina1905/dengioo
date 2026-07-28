#include "dengioo/draw.h"

#include "dengioo/loadgl.h"
#include "dengioo/entrygl.h"
#include "dengioo/buffer.h" //bind

#include "dengioo-utils/debug.h"
#include "dengioo/primitive.h"

Buffer entry_vbo_seq, entry_ibo_seq;
VAO entry_vao_seq;
Shader entry_shader_seq;
const Primitive* current_primitive;

void dengioo_draw_sequence_start(const Primitive* primitive, const Shader* shader)
{
    DENGIOO_DEBUG_ENTER;

    if(GLAD_GL_VERSION_3_2 || GLAD_GL_ES_VERSION_3_2)
    {
        if(dengioo_entrygl_get_enabled())
            dengioo_entrygl_vao(&entry_vao_seq );
        dengioo_vao_bind(&primitive->vao);
    }else
    {
        // get entry stuff
        if(dengioo_entrygl_get_enabled()){
            dengioo_entrygl_buffer(GL_ARRAY_BUFFER, &entry_vbo_seq);
            dengioo_entrygl_buffer(GL_ELEMENT_ARRAY_BUFFER, &entry_ibo_seq );
        }

        dengioo_buffer_bind(GL_ARRAY_BUFFER, &primitive->array);
        dengioo_buffer_bind(GL_ELEMENT_ARRAY_BUFFER, &primitive->index);

        //compat needs attribs enabled before draw
        dengioo_primitive_attributes_enable(primitive, shader);
    }
    if(dengioo_entrygl_get_enabled())
        dengioo_entrygl_shader(&entry_shader_seq );

    current_primitive = primitive;
    dengioo_shader_use(shader);
}

void dengioo_draw_sequence_draw()
{
    //Don't draw if we have an ERROR. Prevent's infinite thrashing of stdout
    glDrawElements(current_primitive->draw_mode, current_primitive->index_count, current_primitive->draw_type, current_primitive->offset);
    DENGIOO_CHECKGL;
}

void dengioo_draw_sequence_end()
{
    if(dengioo_entrygl_get_enabled())
    {
        dengioo_shader_use(&entry_shader_seq);

        if(GLAD_GL_VERSION_3_2 || GLAD_GL_ES_VERSION_3_2)
        {
            dengioo_vao_bind(&entry_vao_seq);
        }else
        {
            dengioo_buffer_bind(GL_ARRAY_BUFFER, &entry_vbo_seq);
            dengioo_buffer_bind(GL_ELEMENT_ARRAY_BUFFER, &entry_ibo_seq);
        }
    }
}

void dengioo_draw_primitive(const Primitive* primitive, const Shader* shader)
{
    dengioo_draw_sequence_start(primitive, shader);
    dengioo_draw_sequence_draw();
    dengioo_draw_sequence_end();
}
