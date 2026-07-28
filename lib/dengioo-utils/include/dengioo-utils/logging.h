#ifndef LOGGING_H
#define LOGGING_H

typedef enum
{
    DENGIOO_LOGGING_COLOR_RED,
    DENGIOO_LOGGING_COLOR_GREEN,
    DENGIOO_LOGGING_COLOR_BLUE,

    DENGIOO_LOGGING_COLOR_CYAN,
    DENGIOO_LOGGING_COLOR_YELLOW,
    DENGIOO_LOGGING_COLOR_MAGENTA,

    DENGIOO_LOGGING_COLOR_WHITE,
    DENGIOO_LOGGING_COLOR_RESET,
}ConsoleColor;

typedef void (*LoggingCallback)(const char* logbuf,const char* tripbuf);

#ifdef __cplusplus
extern "C" {
#endif

int dengiooutils_logging_init();

void dengiooutils_logging_terminate();

void dengiooutils_logging_log(const char* message, ...);

void dengiooutils_logging_addcallback(LoggingCallback callback);

void dengiooutils_logging_set_filelogging(int value);

void dengiooutils_logging_set_msgboxerror(int value);

int dengiooutils_logging_get_msgboxerror();

void dengiooutils_logging_set_consolecolor(ConsoleColor colour);

const char* dengiooutils_logging_get_logfile();
#ifdef __cplusplus
}
#endif

#endif // LOGGING_H


