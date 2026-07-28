#ifndef DENGIOOUTILS_STREAM_H
#define DENGIOOUTILS_STREAM_H

/*! \file stream.h
 *  Data source streaming (files, android asset, memory, pipes etc)
 */

#include <stddef.h> //size_t
#include <stdio.h> //fopen
#include "dengioo_config.h"
#ifdef DENGIOO_ANDROID
#include "dengioo-utils/platform/android.h"
#include <android/asset_manager.h>
#endif

//#ifdef DENGIOO_

typedef enum
{
    DENGIOOUTILS_STREAM_TYPE_FILE,
    DENGIOOUTILS_STREAM_TYPE_ANDROIDASSET,
    DENGIOOUTILS_STREAM_TYPE_MEMORY,
}StreamType;

typedef enum
{
    /* ANDROID ASSET STREAM */
#ifdef DENGIOO_ANDROID
    DENGIOOUTILS_STREAM_MODE_RANDOM = AASSET_MODE_RANDOM,
    DENGIOOUTILS_STREAM_MODE_STREAMING = AASSET_MODE_STREAMING,
    DENGIOOUTILS_STREAM_MODE_BUFFER = AASSET_MODE_BUFFER,
#endif

    /* FILE STREAM */
    DENGIOOUTILS_STREAM_MODE_READ = 4,
    DENGIOOUTILS_STREAM_MODE_WRITE,
    DENGIOOUTILS_STREAM_MODE_APPEND,


}StreamMode;

typedef struct _Stream
{
    FILE* fp;
    char* path;
    const void* buffer;
#ifdef DENGIOO_ANDROID
    AAsset* asset;
#endif
    StreamType type;
    StreamMode mode;
    char eof;
    off_t pos;
    off_t size;
}Stream;

#ifdef __cplusplus
extern "C" {
#endif

int dengiooutils_stream_new(const char* path, StreamType type, StreamMode mode, Stream* stream);

int dengiooutils_stream_new_mem(const void* buffer, size_t sz, Stream* stream);

size_t dengiooutils_stream_read(void* dest, const size_t size, const size_t count, Stream* stream);

size_t dengiooutils_stream_write(const void* src, const size_t size, const size_t count, const Stream* stream);

off_t dengiooutils_stream_seek(Stream* stream, const off_t offset, const int whence);

void dengiooutils_stream_destroy(Stream* stream);

#ifdef __cplusplus
}
#endif
#endif // DENGIOOUTILS_STREAM_H
