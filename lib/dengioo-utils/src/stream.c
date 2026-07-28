#include "dengioo-utils/stream.h"

#include <stdlib.h> //malloc
#include <string.h> //strdup

#include "dengioo-utils/logging.h"

#define DENGIOOUTILS_STREAM_MSG_TYPE4ANDROID "ERROR::StreamType=ANDROIDASSET is only for Android"
#define DENGIOOUTILS_STREAM_MSG_OPENFAILED "ERROR::Failed to open"
#define DENGIOOUTILS_STREAM_MSG_UNKNOWNTYPE "ERROR::Unknown StreamType"
#define DENGIOOUTILS_STREAM_MSG_UNKNOWNMODE "ERROR::Unknown StreamMode"
#define DENGIOOUTILS_STREAM_MSG_RO "ERROR::StreamType is read-only"

int dengiooutils_stream_new(const char* path, StreamType type, StreamMode mode, Stream* stream)
{
    memset(stream, 0, sizeof(Stream));
    if(type == DENGIOOUTILS_STREAM_TYPE_FILE)
    {
        FILE* file = NULL;
        if(mode == DENGIOOUTILS_STREAM_MODE_READ)
        {
            file = fopen(path, "rb");
        }else if(mode == DENGIOOUTILS_STREAM_MODE_WRITE)
        {
            file = fopen(path, "wb");
        }else if(mode == DENGIOOUTILS_STREAM_MODE_APPEND)
        {
            file = fopen(path, "ab");
        }else
        {
            dengiooutils_logging_log(DENGIOOUTILS_STREAM_MSG_UNKNOWNMODE " for [ %s ]", path);
            return 0;
        }

        if(!file)
        {
            dengiooutils_logging_log(DENGIOOUTILS_STREAM_MSG_OPENFAILED " [ %s ]", path);
            return 0;
        }

        stream->path = strdup(path);
        stream->fp = file;
        stream->type = type;
        stream->mode = mode;
        fseeko(stream->fp, 0, SEEK_END);
        stream->size = ftello(stream->fp);
        rewind(stream->fp);
        return 1;
    }else if(type == DENGIOOUTILS_STREAM_TYPE_ANDROIDASSET)
    {
#ifdef DENGIOO_ANDROID
        StreamMode _mode = mode;
        if(mode == DENGIOOUTILS_STREAM_MODE_READ)
        {
            // assume its buffer
            _mode = DENGIOOUTILS_STREAM_MODE_BUFFER;
        }else if(mode > DENGIOOUTILS_STREAM_MODE_READ)
        {
            dengiooutils_logging_log(DENGIOOUTILS_STREAM_MSG_UNKNOWNMODE);
            return 0;
        }

        AAssetManager* mgr = dengiooutils_android_get_assetmgr();
        AAsset* asset = AAssetManager_open(mgr, path, _mode);

        if(!asset)
        {
            dengiooutils_logging_log(DENGIOOUTILS_STREAM_MSG_OPENFAILED " [ %s ]", path);
            return 0;
        }

        stream->path = strdup(path);
        stream->asset = asset;
        stream->type = type;
        stream->mode = _mode;
        stream->size = AAsset_getLength(asset);
        stream->buffer = AAsset_getBuffer(asset);
        return 1;
#else
        dengiooutils_logging_log(DENGIOOUTILS_STREAM_MSG_TYPE4ANDROID);
        return 0;
#endif
    }else
    {
        dengiooutils_logging_log(DENGIOOUTILS_STREAM_MSG_UNKNOWNTYPE);
        return 0;
    }
}

int dengiooutils_stream_new_mem(const void* buffer, size_t sz, Stream* stream)
{
    memset(stream, 0, sizeof(Stream));
    stream->buffer = buffer;
    stream->size = sz;
    stream->type = DENGIOOUTILS_STREAM_TYPE_MEMORY;
    return 1;
}
size_t dengiooutils_stream_read(void* dest, const size_t size, const size_t count, Stream* stream)
{
    size_t ret = 0;
    if(stream->type == DENGIOOUTILS_STREAM_TYPE_FILE)
    {
        ret = fread(dest, size, count, stream->fp);
        stream->eof = feof(stream->fp);
    }else if(stream->type == DENGIOOUTILS_STREAM_TYPE_ANDROIDASSET)
    {
#ifdef DENGIOO_ANDROID
        ret = AAsset_read(stream->asset, dest, size * count);
#else
        dengiooutils_logging_log(DENGIOOUTILS_STREAM_MSG_TYPE4ANDROID);
#endif
    }else if (stream->type == DENGIOOUTILS_STREAM_TYPE_MEMORY)
    {
        memcpy(dest, stream->buffer + stream->pos, size * count);
        stream->pos += size * count;
        stream->eof = stream->pos >= stream->size;
        return size;
    }else
    {
        dengiooutils_logging_log(DENGIOOUTILS_STREAM_MSG_UNKNOWNTYPE);
        return 0;
    }
    return ret;
}
;
size_t dengiooutils_stream_write(const void* src, const size_t size, const size_t count, const Stream* stream)
{
    if(stream->type == DENGIOOUTILS_STREAM_TYPE_FILE)
    {
        return fwrite(src, size, count, stream->fp);
    }else if(stream->type == DENGIOOUTILS_STREAM_TYPE_ANDROIDASSET || stream->type == DENGIOOUTILS_STREAM_TYPE_MEMORY) 
    {
        dengiooutils_logging_log(DENGIOOUTILS_STREAM_MSG_RO);
        return 0;
    }else
    {
        dengiooutils_logging_log(DENGIOOUTILS_STREAM_MSG_UNKNOWNTYPE);
        return 0;
    }
}

off_t dengiooutils_stream_seek(Stream* stream, const off_t offset, const int whence)
{
    if(stream->type == DENGIOOUTILS_STREAM_TYPE_FILE)
    {
        fseeko(stream->fp, offset, whence);
        stream->pos = ftello(stream->fp);
        return stream->pos;
    }else if(stream->type == DENGIOOUTILS_STREAM_TYPE_ANDROIDASSET)
    {
#ifdef DENGIOO_ANDROID
        return AAsset_seek(stream->asset, offset, whence);
#else
        dengiooutils_logging_log(DENGIOOUTILS_STREAM_MSG_TYPE4ANDROID);
        return 0;
#endif
    }else if(stream->type == DENGIOOUTILS_STREAM_TYPE_MEMORY)
    {
        if(whence == SEEK_CUR)
            stream->pos += offset;
        else if(whence == SEEK_SET)
            stream->pos = offset;
        else if(whence == SEEK_END)
            stream->pos = stream->size + offset;
        /* cant have memory stream reading random memory! */
        stream->eof = stream->pos >= stream->size;
        return stream->pos;
    }else{
        dengiooutils_logging_log(DENGIOOUTILS_STREAM_MSG_UNKNOWNTYPE);
        return 0;
    }
}

void dengiooutils_stream_destroy(Stream* stream)
{
    if(stream->fp)
        fclose(stream->fp);
#ifdef DENGIOO_ANDROID
    if(stream->asset)
        AAsset_close(stream->asset);
#endif
    free(stream->path);
}
