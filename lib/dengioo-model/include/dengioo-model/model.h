#ifndef MODEL_H
#define MODEL_H
#include "dengioo/primitive.h"

#include <stdint.h> //uint16,32

typedef enum DengiooModelFormat
{
     DENGIOO_MODEL_FORMAT_OBJ
}DengiooModelFormat;

#ifdef __cplusplus
extern "C" {
#endif

Primitive* dengioomodel_load_file(DengiooModelFormat format, const char* file, size_t* meshes , const Shader* shader);

Primitive* dengioomodel_load_mem(DengiooModelFormat format, const void* mem, const size_t sz, size_t* meshes, const Shader* shader);

#ifdef __cplusplus
}
#endif
#endif
