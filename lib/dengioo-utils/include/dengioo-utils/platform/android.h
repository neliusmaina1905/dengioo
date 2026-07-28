#ifndef ANDROID_H
#define ANDROID_H

#include <android/native_app_glue/android_native_app_glue.h>

#include "dengioo-utils/filesys.h" //f2m

typedef void (*DengiooAndroidAppFunc)(struct android_app*);
typedef int32_t (*DengiooAndroidInputFunc)(struct android_app* app, AInputEvent* event);

#ifdef __cplusplus
extern "C" {
#endif


typedef enum{
    DENGIOOUTILS_ANDROID_APPFUNC_INITWINDOW,
    DENGIOOUTILS_ANDROID_APPFUNC_TERMINATE,
    DENGIOOUTILS_ANDROID_APPFUNC_RESUME,
    DENGIOOUTILS_ANDROID_APPFUNC_PAUSE,

    DENGIOOUTILS_ANDROID_APPFUNC_ALL,

    DENGIOOUTILS_ANDROID_APPFUNC_COUNT
}DengiooAndroidAppFuncType;

struct android_app* dengiooutils_android_get_app();

void dengiooutils_android_set_app(struct android_app* app);
void dengiooutils_android_set_appfunc(DengiooAndroidAppFunc func, DengiooAndroidAppFuncType type);
void dengiooutils_android_set_inputfunc(DengiooAndroidInputFunc func);

void dengiooutils_android_set_initfunc(DengiooAndroidAppFunc func);
void dengiooutils_android_set_terminatefunc(DengiooAndroidAppFunc func);

int dengiooutils_android_pollevents();
int dengiooutils_android_waitevents();

void dengiooutils_android_handle_backbutton(int state);
void dengiooutils_android_set_backbuttonfunc(DengiooAndroidAppFunc func);

/*void dengiooutils_android_set_filesdir();*/
/*void dengiooutils_android_set_cachedir();*/
int dengiooutils_android_asset2file2mem(File2Mem* f2m);

ANativeWindow* dengiooutils_android_get_window();
AAssetManager* dengiooutils_android_get_assetmgr();
int dengiooutils_android_get_activityfocused();

int dengiooutils_android_iswindowrunning();

#ifdef __cplusplus
}
#endif

#endif // ANDROID_H
