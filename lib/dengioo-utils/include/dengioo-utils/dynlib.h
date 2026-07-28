#ifndef DYNLIB_H
#define DYNLIB_H

#include "dengioo_config.h"
typedef void* DynLib;

#ifdef __cplusplus
extern "C" {
#endif

DynLib dengiooutils_dynlib_open(const char* path);

void dengiooutils_dynlib_close(DynLib dynlib);

void* dengiooutils_dynlib_get_sym(const DynLib dynlib, const char* name);

#ifdef __cplusplus
}
#endif

#endif // DYNLIB_H
