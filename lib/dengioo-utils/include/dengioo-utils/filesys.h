#ifndef FILESYS_H
#define FILESYS_H

#include "dengioo_config.h" //DENGIOO_WIN, LINUX
#if defined (DENGIOO_LINUX)
#define DENGIOO_PATH_SEP '/'
#elif defined(DENGIOO_WIN32)
#define DENGIOO_PATH_SEP '\\'
#endif

#include <stddef.h> //size_t

//TODO : Implement chunking to load bigger files
typedef struct File2Mem
{
    const char* file;
    void* mem;
    size_t size;
}File2Mem;

#ifdef __cplusplus
extern "C" {
#endif

int dengiooutils_filesys_init();

int dengiooutils_filesys_isinit();

void dengiooutils_filesys_terminate();

int dengiooutils_filesys_file2mem_load(File2Mem* file2mem);

void dengiooutils_filesys_file2mem_free(File2Mem* file2mem);

const char* dengiooutils_filesys_get_srcdir();

const char* dengiooutils_filesys_get_assetsdir();

void dengiooutils_filesys_set_filesdir(const char* dir);

void dengiooutils_filesys_set_cachedir(const char* dir);

const char* dengiooutils_filesys_get_filesdir();

const char* dengiooutils_filesys_get_filesdir_dengioo();

const char* dengiooutils_filesys_get_cachedir();

#ifdef __cplusplus
}
#endif

#endif // FILE2MEM_H
