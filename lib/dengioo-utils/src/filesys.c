#include "dengioo-utils/filesys.h"
#include "dengioo-utils/os.h"

#include <stdio.h>  //fopen, fread
#include <stdlib.h> //malloc
#include <string.h> //str

#include "dengioo-utils/logging.h"
#ifdef DENGIOO_ANDROID
#include "dengioo-utils/platform/android.h"
#endif
const size_t dirbuflen = 2048;
char* srcdir = NULL,* assetdir = NULL,* cachedir = NULL,* filesdir = NULL;
int hasloggedassetdir=0, filesysinit = 0;

int dengiooutils_filesys_init()
{
    if(filesysinit)
        return 0;

    srcdir = calloc(dirbuflen, sizeof(char));
    assetdir = calloc(dirbuflen, sizeof(char));
    cachedir = calloc(dirbuflen, sizeof(char));
    filesdir = calloc(dirbuflen, sizeof(char));
    filesysinit = assetdir && srcdir && cachedir && filesdir;

    return filesysinit;
}

int dengiooutils_filesys_isinit()
{
    return filesysinit;
}

void dengiooutils_filesys_terminate()
{
    free(assetdir);
    free(srcdir);
    free(cachedir);
    free(filesdir);
}

int dengiooutils_filesys_file2mem_load(File2Mem* file2mem)
{
    file2mem->size = 0;
    FILE* fp = fopen(file2mem->file, "rb");
    if(!fp)
    {
        dengiooutils_logging_log("ERROR::DENGIOO_UTILS_FILE2MEM::CANNOT_READ::%s", file2mem->file);
        return 0;
    }else
    {
        fseek(fp, 0, SEEK_END);
        file2mem->size = ftell(fp);
        rewind(fp);

        // +1 = '\0'
        file2mem->mem = malloc(file2mem->size + 1);
        memset(file2mem->mem, 0, file2mem->size + 1);
        if(file2mem)
        {
            fread(file2mem->mem, 1, file2mem->size, fp);
        }else
        {
            dengiooutils_logging_log("ERROR::DENGIOO_UTILS_FILE2MEM::malloc failed!");
            return 0;
        }

        fclose(fp);
        return 1;
    }
}

void dengiooutils_filesys_file2mem_free(File2Mem* file2mem)
{
    if(file2mem->mem)
        free(file2mem->mem);
    else
        dengiooutils_logging_log("ERROR::DENGIOO_UTILS_FILE2MEM::can't free invalid memory!");
}

const char* dengiooutils_filesys_get_srcdir()
{
    if(!srcdir)
    {
        dengiooutils_logging_log("ERROR::cannot get srcdir. filesys has not been init!");
        return NULL;
    }
    memset(srcdir, 0, dirbuflen);
    #ifndef DENGIOO_HIDESRCDIR
    const char* thisfile = __FILE__;
    const char* thisfile_dir = strstr(thisfile, "dengioo");
    if (thisfile_dir) {
        size_t strln = strlen(thisfile) - strlen(thisfile_dir) + strlen("dengioo");
        strncpy(srcdir, thisfile, strln);
    }
    #endif
    if (strlen(srcdir)==0)
        dengiooutils_logging_log("WARNING::srcdir was hidden by distributor");

    return srcdir;

}

const char* _dengiooutils_filesys_get_assetsdir_resolve(const char* dir)
{
    //check direxists. expand this to check sth cool like an md5 hash or file list

    snprintf(assetdir, dirbuflen, "%s/assets", dir);
    if (dengiooutils_os_direxist(assetdir)) {
        if(!hasloggedassetdir)
        {
            dengiooutils_logging_log("INFO::using asset dir %s", assetdir);
            hasloggedassetdir=1;
        }
        return assetdir;
    }

    return NULL;
}

const char* dengiooutils_filesys_get_assetsdir()
{
#ifdef DENGIOO_ANDROID
    //load from AAssetManager
    return "";
#endif

    if(!assetdir)
    {
        dengiooutils_logging_log("ERROR::cannot get assetsdir. filesys has not been init!");
        return NULL;
    }

    //Check for assets from cwd compile
    if (_dengiooutils_filesys_get_assetsdir_resolve(dengiooutils_os_get_cwd()))
        return assetdir;

    //Check for assets from envvar
    const char* envvar = getenv("DENGIOOASSETS");
    if(envvar)
    {
        char* envvardup=strdup(envvar);

        //ensure no "assets" in str
        char* aasetsinstr=strstr(envvardup,"assets");
        if(aasetsinstr)
            memset(aasetsinstr,0,strlen("assets"));

        //may have naively put a '/' or '\' at end
        if(envvardup[strlen(envvardup)-1] == DENGIOO_PATH_SEP)
            envvardup[strlen(envvardup)-1]=0;

        //resolve...
        const char* assets=_dengiooutils_filesys_get_assetsdir_resolve(envvardup);
        free(envvardup);

        if(assets)
            return assets;
    }

    //Check for assets from dengioo filesdir
    if (_dengiooutils_filesys_get_assetsdir_resolve(dengiooutils_filesys_get_filesdir_dengioo()))
    {
        return assetdir;
    }

    /*
     * if all fails, use compile dir. this is very very very risky if sources compiled
     * on one machine try looking this up
     *
     * like for eg.
     * - compiling sources on Linux then running a test in wine
     * - setting python path with a linux path on a windows build
     */

/*    if (_dengiooutils_filesys_get_assetsdir_resolve(dengiooutils_filesys_get_srcdir()))*/
    /*{*/
        /*dengiooutils_logging_log("WARNING::Using srcdir as assets dir");*/
        /*return assetdir;*/
    /*}*/


    dengiooutils_logging_log("WARNING::Could not find assets directory.\n"
                             "Try:\n\t"
                             "-moving it next to the executable\n\t"
                             "-moving it to %s\n\t"
                             "-setting envvar DENGIOOASSETS\n\t"
                             "-recompiling sources on this machine\n\t"
                             "\n"
                             "*dengioo v0.8.1 and later supports zipped assets if assets.zip is copied to current working directory*\n\t",
                             dengiooutils_filesys_get_filesdir_dengioo()
            );

    return NULL;
}

const char* dengiooutils_filesys_get_filesdir()
{
#ifdef DENGIOO_ANDROID
    struct android_app* app = dengiooutils_android_get_app();
    snprintf(filesdir, dirbuflen, "%s",app->activity->externalDataPath);
#elif defined(DENGIOO_LINUX)
    snprintf(filesdir, dirbuflen, "%s/.local/share",getenv("HOME"));
#elif defined(DENGIOO_WIN32)
    snprintf(filesdir, dirbuflen, "%s", getenv("APPDATA"));
#endif
    if(!dengiooutils_os_direxist(filesdir))
        dengiooutils_os_mkdir(filesdir);
    return filesdir;
}

const char* dengiooutils_filesys_get_filesdir_dengioo()
{
    char* files = strdup(dengiooutils_filesys_get_filesdir());
    snprintf(filesdir, dirbuflen, "%s/dengioo", files);
    free(files);
    dengiooutils_os_mkdir(filesdir);
    return filesdir;
}

const char* dengiooutils_filesys_get_cachedir()
{
#ifdef DENGIOO_ANDROID
    struct android_app* app = dengiooutils_android_get_app();
    char* files = strdup(app->activity->externalDataPath);
    *strrchr(files, '/') = 0;
    snprintf(cachedir, dirbuflen, "%s/cache",files);
    free(files);
    //Set by jni by dengioo_android_set_cachedir
#elif defined(DENGIOO_LINUX)
    snprintf(cachedir, dirbuflen, "%s/.cache",getenv("HOME"));
#elif defined(DENGIOO_WIN32)
    snprintf(cachedir, dirbuflen, "%s", getenv("TEMP"));
#endif
    dengiooutils_os_mkdir(cachedir);
    return cachedir;
}

void dengiooutils_filesys_set_filesdir(const char* dir)
{
    if(!filesdir)
    {
        dengiooutils_logging_log("ERROR::cannot set filesdir. filesys has not been init!");
        return;
    }

    snprintf(filesdir, dirbuflen, "%s", dir);
}

void dengiooutils_filesys_set_cachedir(const char* dir)
{
    if(!cachedir)
    {
        dengiooutils_logging_log("ERROR::cannot set cachedir. filesys has not been init!");
        return;
    }

    snprintf(cachedir, dirbuflen, "%s", dir);
}
