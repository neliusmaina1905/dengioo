#include <dengioo-utils/logging.h>
#include <dengioo-utils/filesys.h>
int main(int argc, char *argv[])
{
    //no need to init log to log
    dengiooutils_logging_log("hello world");

    //colors
    dengiooutils_logging_set_consolecolor(DENGIOO_LOGGING_COLOR_GREEN);
    dengiooutils_logging_log("hello world!");
    dengiooutils_logging_log("green colors!");
    //remember to reset
    dengiooutils_logging_set_consolecolor(DENGIOO_LOGGING_COLOR_RESET);
    dengiooutils_logging_log("default color");

    /*
     * some strings trigger a certain color then reset after print.
     * see lib/dengioo-utils/src/logging.c logpairs struct and
     * `logpairs` static const variable
     */
    dengiooutils_logging_log("INFO::green for info");
    dengiooutils_logging_log("WARNING::yellow for warnings");
    dengiooutils_logging_log("GL::magenta for opengl errors");
    dengiooutils_logging_log("TODO::cyan for todo. added because its very easy to add new colors!");

    dengiooutils_logging_log("ERROR::red for general errors");
    dengiooutils_logging_set_msgboxerror(1);
    dengiooutils_logging_log("ERROR::msgboxerror throws a messagebox on each error\n"
                             "beware this causes memory leaks if using gtk!\n"
                             "https://stackoverflow.com/questions/16659781/memory-leaks-in-gtk-hello-world-program");

    dengiooutils_logging_set_filelogging(1);
    dengiooutils_logging_log("WARNING::its possible to log to a file [ %s ] if its writable."
                             "triggers like INFO:: will not be cleared.",
                             dengiooutils_logging_get_logfile());

    dengiooutils_filesys_init();
    dengiooutils_logging_log("INFO::if filesys is init, its will always be writable."
                             " as it will be redirected to a user file [ %s ] "
                             "useful for android",
                             dengiooutils_logging_get_logfile());
    dengiooutils_filesys_terminate();
    return 0;
}
