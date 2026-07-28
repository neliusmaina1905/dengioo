#include "dengioo/vao.h"

#include "dengioo/loadgl.h"

#include "dengioo-utils/logging.h"
#include "dengioo-utils/debug.h"
void dengioo_vao_gen(size_t count, VAO* vaos)
{
    DENGIOO_DEBUG_ENTER;

    for(size_t i = 0; i < count; i++)
    {
        if(glad_glGenVertexArrays)
            glGenVertexArrays(1, &vaos[i].vao);
        else
            dengiooutils_logging_log("WARNING::glad_glGenVertexArrays not found!");
        DENGIOO_CHECKGL;
    }
}

void dengioo_vao_bind(const VAO* vao)
{
    DENGIOO_DEBUG_ENTER;

    uint32_t _vao = 0;
    if(vao)
        _vao = vao->vao;

    if(glad_glBindVertexArray)
        glBindVertexArray(_vao);
    else
        dengiooutils_logging_log("WARNING::glad_glGenVertexArrays not found!");

    DENGIOO_CHECKGL;

}

void dengioo_vao_destroy(size_t count, VAO* vaos)
{
    DENGIOO_DEBUG_ENTER;

    for(size_t i = 0; i < count; i++)
    {
        if(glad_glDeleteVertexArrays)
            glDeleteVertexArrays(1, &vaos[i].vao);
        else
            dengiooutils_logging_log("WARNING::glad_glGenVertexArrays not found!");

        DENGIOO_CHECKGL;
    }
}
