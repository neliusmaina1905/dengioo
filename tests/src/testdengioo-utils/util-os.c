#include <dengioo-utils/os.h>
#include <dengioo-utils/logging.h>

#include <stdlib.h> //free
int main(int argc, char** argv)
{
    //Not a must. But here to init GTK3
    dengiooutils_os_init(argc, argv);

    const char* dir ="testdir/recursive/nonexistdir/yes";

    //Create a recursive directory
    if(dengiooutils_os_mkdir(dir))
        dengiooutils_logging_log("INFO::created dir %s", dir);
    else
        dengiooutils_logging_log("ERROR::cannot create dir %s", dir);

    dengiooutils_logging_log("INFO::dir . has %d files", dengiooutils_os_dir_filecount("."));

    //Some dialogs
    dengiooutils_os_dialog_messagebox("hello", "world", 0);

    dengiooutils_os_dialog_messagebox("this is", "an error!", 1);

    //Open/Save file dialog
    char* openfile = dengiooutils_os_dialog_fileopen("Open any file...");
    if(openfile)
    {
        dengiooutils_os_dialog_messagebox("you tried opening", openfile, 0);
        free(openfile);
    }

    char* savefile = dengiooutils_os_dialog_filesave("Type any filename...");
    if(savefile)
    {
        dengiooutils_os_dialog_messagebox("you tried saving", savefile, 0);
        free(savefile);
    }

    return 0;
}

