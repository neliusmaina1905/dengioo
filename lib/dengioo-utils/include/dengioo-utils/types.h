#ifndef DENGIOOUTILS_TYPES_H
#define DENGIOOUTILS_TYPES_H

#include <stddef.h>

/* basically aliases to base types (and some base derived types like size_t)
 * and their printf format strings 
 */
typedef enum
{
    DENGIOOUTILS_TYPE_NONE, /* void */
    DENGIOOUTILS_TYPE_POINTER,

    DENGIOOUTILS_TYPE_UINT8,
    DENGIOOUTILS_TYPE_UINT16,
    DENGIOOUTILS_TYPE_UINT32,
    DENGIOOUTILS_TYPE_UINT64,

    DENGIOOUTILS_TYPE_INT8,
    DENGIOOUTILS_TYPE_INT16,
    DENGIOOUTILS_TYPE_INT32,
    DENGIOOUTILS_TYPE_INT64,

    DENGIOOUTILS_TYPE_CHAR,

    DENGIOOUTILS_TYPE_FLOAT,
    DENGIOOUTILS_TYPE_DOUBLE,

    DENGIOOUTILS_TYPE_SIZE_T,

    DENGIOOUTILS_TYPE_COUNT
}DengiooType;

#ifdef __cplusplus
extern "C" {
#endif

const char* dengiooutils_types_get_formatstring(DengiooType type);

size_t dengiooutils_types_get_size(DengiooType type);

int dengiooutils_types_parse(DengiooType type, const char* str, void* dest);

int dengiooutils_types_tostr(DengiooType type, char* str, size_t sz, const void* src);

#ifdef __cplusplus
}
#endif

#endif
