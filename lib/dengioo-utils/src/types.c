#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#include "dengioo-utils/types.h"
#include "dengioo-utils/macros.h"

typedef struct
{
    DengiooType type;
    const char* formatstr;
    const size_t size;
}TypeMap;

#ifdef DENGIOO_WIN32

#ifdef _WIN64
#define WORDSZ 64
#else
#define WORDSZ 32
#endif

#else
#define WORDSZ __WORDSIZE
#endif

#define UINT32_FMTSTR "%u"
#if WORDSZ == 64 
#define UINT64_FMTSTR "%lu"
#else
#define UINT64_FMTSTR "%llu"
#endif


static const TypeMap dengiooutils_types_map[DENGIOOUTILS_TYPE_COUNT] = 
{
    {DENGIOOUTILS_TYPE_NONE, NULL, sizeof(void) },

#ifdef DENGIOO_WIN32
    {DENGIOOUTILS_TYPE_POINTER, "0x%p", sizeof(void*) },
#else
    {DENGIOOUTILS_TYPE_POINTER, "%p", sizeof(void*) },
#endif
    {DENGIOOUTILS_TYPE_UINT8, "%hhu", sizeof(uint8_t) },
    {DENGIOOUTILS_TYPE_UINT16, "%hu", sizeof(uint16_t) },
    {DENGIOOUTILS_TYPE_UINT32, UINT32_FMTSTR, sizeof(uint32_t) },
    {DENGIOOUTILS_TYPE_UINT64, UINT64_FMTSTR, sizeof(uint64_t) },


    {DENGIOOUTILS_TYPE_INT8, "%hhd", sizeof(int8_t) },
    {DENGIOOUTILS_TYPE_INT16, "%hd", sizeof(int16_t) },
    {DENGIOOUTILS_TYPE_INT32, "%d", sizeof(int32_t) },
#if WORDSZ == 64 
    {DENGIOOUTILS_TYPE_INT64, "%ld", sizeof(int64_t) },
#else
    {DENGIOOUTILS_TYPE_INT64, "%lld", sizeof(int64_t) },
#endif
    {DENGIOOUTILS_TYPE_CHAR, "%c", sizeof(char)},

    {DENGIOOUTILS_TYPE_FLOAT, "%f", sizeof(float) },
    {DENGIOOUTILS_TYPE_DOUBLE, "%lf", sizeof(double) },
#ifdef DENGIOO_WIN32
    #if WORDSZ == 64
    {DENGIOOUTILS_TYPE_SIZE_T, UINT64_FMTSTR, sizeof(size_t) },
#else
    {DENGIOOUTILS_TYPE_SIZE_T, UINT32_FMTSTR, sizeof(size_t) },
#endif
#else   
    {DENGIOOUTILS_TYPE_SIZE_T, "%zu", sizeof(size_t) },
#endif
};

const char* dengiooutils_types_get_formatstring(DengiooType type)
{
    for(size_t i = 0; i < DENGIOO_ARY_SZ(dengiooutils_types_map); i++)
    {
        if(dengiooutils_types_map[i].type == type)
            return dengiooutils_types_map[i].formatstr;
    }
    return NULL;
}
size_t dengiooutils_types_get_size(DengiooType type)
{
    for(size_t i = 0; i < DENGIOO_ARY_SZ(dengiooutils_types_map); i++)
    {
        if(dengiooutils_types_map[i].type == type)
            return dengiooutils_types_map[i].size;
    }
    return 0;
}

int dengiooutils_types_tostr(DengiooType type, char* str, size_t len, const void* src)
{
    const char* fmtstr = dengiooutils_types_get_formatstring(type); 

    if(type == DENGIOOUTILS_TYPE_UINT8)
        return snprintf(str, len, fmtstr, *(uint8_t*)src);
    else if(type == DENGIOOUTILS_TYPE_UINT16)
        return snprintf(str, len, fmtstr, *(uint16_t*)src);
    else if(type == DENGIOOUTILS_TYPE_UINT32)
        return snprintf(str, len,fmtstr, *(uint32_t*)src);
    else if(type == DENGIOOUTILS_TYPE_UINT64)
        return snprintf(str, len, fmtstr, *(uint64_t*)src);

    else if(type == DENGIOOUTILS_TYPE_INT8)
        return snprintf(str, len, fmtstr, *(int8_t*)src);
    else if(type == DENGIOOUTILS_TYPE_INT16)
        return snprintf(str, len, fmtstr, *(int16_t*)src);
    else if(type == DENGIOOUTILS_TYPE_INT32)
        return snprintf(str, len,fmtstr, *(int32_t*)src);
    else if(type == DENGIOOUTILS_TYPE_INT64)
        return snprintf(str, len, fmtstr, *(int64_t*)src);

    else if(type == DENGIOOUTILS_TYPE_CHAR)
        return snprintf(str, len, fmtstr, *(char*)src);

    else if(type == DENGIOOUTILS_TYPE_FLOAT)
        return snprintf(str, len, fmtstr, *(float*)src);
    else if(type == DENGIOOUTILS_TYPE_DOUBLE)
        return snprintf(str, len, fmtstr, *(double*)src);
    else if(type == DENGIOOUTILS_TYPE_SIZE_T)
        return snprintf(str, len, fmtstr, *(size_t*)src);
    
    return 0;
}

int dengiooutils_types_parse(DengiooType type, const char* str, void* dest)
{
    const char* fmtstr = dengiooutils_types_get_formatstring(type); 
    if(type == DENGIOOUTILS_TYPE_UINT8)
        return sscanf(str, fmtstr, (uint8_t*)dest);
    else if(type == DENGIOOUTILS_TYPE_UINT16)
        return sscanf(str, fmtstr, (uint16_t*)dest);
    else if(type == DENGIOOUTILS_TYPE_UINT32)
        return sscanf(str,fmtstr, (uint32_t*)dest);
    else if(type == DENGIOOUTILS_TYPE_UINT64)
        return sscanf(str, fmtstr, (uint64_t*)dest);

    else if(type == DENGIOOUTILS_TYPE_INT8)
        return sscanf(str, fmtstr, (int8_t*)dest);
    else if(type == DENGIOOUTILS_TYPE_INT16)
        return sscanf(str, fmtstr, (int16_t*)dest);
    else if(type == DENGIOOUTILS_TYPE_INT32)
        return sscanf(str,fmtstr, (int32_t*)dest);
    else if(type == DENGIOOUTILS_TYPE_INT64)
        return sscanf(str, fmtstr, (int64_t*)dest);

    else if(type == DENGIOOUTILS_TYPE_CHAR)
        return sscanf(str, fmtstr, (char*)dest);

    else if(type == DENGIOOUTILS_TYPE_FLOAT)
        return sscanf(str, fmtstr, (float*)dest);
    else if(type == DENGIOOUTILS_TYPE_DOUBLE)
        return sscanf(str, fmtstr, (double*)dest);
    else if(type == DENGIOOUTILS_TYPE_SIZE_T)
        return sscanf(str, fmtstr, (size_t*)dest);

    return 0;
}
