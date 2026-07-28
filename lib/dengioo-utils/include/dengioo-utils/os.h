#ifndef OS_H
#define OS_H

#ifdef __cplusplus
extern "C" {
#endif

void dengiooutils_os_init(int argc, char** argv);

int dengiooutils_os_mkdir(const char* directory);

int dengiooutils_os_direxist(const char* directory);

int dengiooutils_os_dir_filecount(const char* directory);

void dengiooutils_os_dialog_messagebox(const char* title , const char* message, int error);

char* dengiooutils_os_dialog_fileopen(const char* title);

char* dengiooutils_os_dialog_filesave(const char* title);

const char* dengiooutils_os_get_cwd();

#ifdef __cplusplus
}
#endif

#endif // OS_H
