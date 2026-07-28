#include "dengioo-utils/assets.h"

#include <stdio.h>
#include <string.h>

#include "dengioo-utils/macros.h"
#include "dengioo-utils/stream.h"
#include "dengioo-utils/zipread.h"
#include "dengioo-utils/logging.h"
#include "dengioo-utils/filesys.h"

int _dengiooutils_assets_loaded = 0;
ZipRead _dengiooutils_assets_zip;
Stream _dengiooutils_assets_zipstream;
int dengiooutils_assets_zip_load(const char* extrapaths)
{
    memset(&_dengiooutils_assets_zip, 0, sizeof(_dengiooutils_assets_zip));
    memset(&_dengiooutils_assets_zipstream, 0, sizeof(_dengiooutils_assets_zipstream));
    /* load assets.zip */
    /*TODO: could we load assets.zip from apk assets? */
#ifndef DENGIOO_ANDROID
    char buf[2048];
    /* hit or miss, i guess they never miss huh :( */
    static const char* possible_assetszip_paths[] = 
    {
        "../../../share/dengioo-%s/assets.zip",
        "../../share/dengioo-%s/assets.zip",
        "../share/dengioo-%s/assets.zip",
        "share/dengioo-%s/assets.zip",
        "assets.zip",
        "/usr/share/dengioo-%s/assets.zip",
        "/usr/local/share/dengioo-%s/assets.zip",
    };
    for(size_t i = 0; i < DENGIOO_ARY_SZ(possible_assetszip_paths); i++)
    {
        snprintf(buf, sizeof(buf), possible_assetszip_paths[i], DENGIOO_VERSION);
        FILE* ok = fopen(buf, "rb");
        if(ok != NULL)
        {
            fclose(ok);
            if(dengiooutils_stream_new(buf, DENGIOOUTILS_STREAM_TYPE_FILE, DENGIOOUTILS_STREAM_MODE_READ, &_dengiooutils_assets_zipstream) && dengiooutils_zipread_load(&_dengiooutils_assets_zipstream, &_dengiooutils_assets_zip))
            {
                dengiooutils_logging_log("TODO::load assets.zip from %s. cd_records: %u",
                        buf, _dengiooutils_assets_zip.eocdr.cd_records);
                _dengiooutils_assets_loaded = 1;
                return 1;

            }
        }
    }
#endif
    return 0;

}
int dengiooutils_assets_zip_loaded()
{
    return _dengiooutils_assets_loaded;
}
int dengiooutils_assets_load(const char* path, void** mem, size_t* length)
{
    File2Mem f2m;
    memset(&f2m, 0, sizeof(f2m));
    CDFHR* cdfhr;
    char buf[2048];

#ifdef DENGIOO_ANDROID
    f2m.file = path;
    dengiooutils_android_asset2file2mem(&f2m);
#endif

    if(f2m.mem == NULL && _dengiooutils_assets_loaded && _dengiooutils_assets_zip.eocdr.cd_records > 0 && dengiooutils_zipread_find_cdfhr(path, &cdfhr, &_dengiooutils_assets_zip))
    {
        dengiooutils_zipread_decompress_cdfhr_mem(&_dengiooutils_assets_zipstream, cdfhr, &f2m.mem, (uint32_t*)&f2m.size);
        dengiooutils_logging_log("TODO::load %s from assets.zip", path);
    }

    if(f2m.mem == NULL)
    {
        snprintf(buf, sizeof(buf),
                "%s/%s",
                dengiooutils_filesys_get_assetsdir(), path);
        f2m.file = buf;
        dengiooutils_filesys_file2mem_load(&f2m);

    }
    *mem = f2m.mem;
    if(length)
        *length = f2m.size;
    return 1;
}

void dengiooutils_assets_zip_free()
{
    dengiooutils_zipread_free(&_dengiooutils_assets_zip);
    dengiooutils_stream_destroy(&_dengiooutils_assets_zipstream);
}

