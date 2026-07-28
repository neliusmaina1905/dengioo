#include <dengioo-utils/filesys.h>
#include <dengioo-utils/logging.h>

#include <dengioo-utils/rng.h>

int main(int argc, char** argv)
{
    if(argc < 2)
        dengiooutils_logging_log("ERROR::Specify a file to argv[1]");

    dengiooutils_filesys_init();

    File2Mem test;
    test.file = argv[1];
    if(dengiooutils_filesys_file2mem_load(&test))
    {
        dengiooutils_logging_log("INFO::loaded %s. sz : %zu bytes", test.file, test.size);

        dengiooutils_filesys_file2mem_free(&test);
    }

    dengiooutils_logging_log("files : %s", dengiooutils_filesys_get_filesdir());

    dengiooutils_logging_log("cache : %s", dengiooutils_filesys_get_cachedir());

    dengiooutils_filesys_get_assetsdir();

    dengiooutils_filesys_terminate();
}
