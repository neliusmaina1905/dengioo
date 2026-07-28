#ifndef DEBUG_H
#define DEBUG_H

#define DENGIOO_DEBUG_ENTER dengiooutils_debug_enter(__FUNCTION__,__FILE__,__LINE__)

#ifdef __cplusplus
extern "C" {
#endif

void dengiooutils_debug_init();

void dengiooutils_debug_terminate();

void dengiooutils_debug_enter(const char* function,const char* file,const int line);

void dengiooutils_debug_trace_push(const char* str);

void dengiooutils_debug_trace_dump();

#ifdef __cplusplus
}
#endif

#endif // DEBUG_H
