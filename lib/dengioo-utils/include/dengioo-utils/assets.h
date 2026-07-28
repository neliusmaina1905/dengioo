#ifndef DENGIOO_ASSETS_H
#define DENGIOO_ASSETS_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif


int dengiooutils_assets_zip_load(const char* extrapaths);
void dengiooutils_assets_zip_free();
int dengiooutils_assets_zip_loaded();
int dengiooutils_assets_load(const char* path, void** mem, size_t* length);

#ifdef __cplusplus
}
#endif

#endif
