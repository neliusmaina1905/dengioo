#ifndef DENGIOOSCRIPT_PYTHON_PYTHON_H
#define DENGIOOSCRIPT_PYTHON_PYTHON_H

#include "dengioo-script/script.h"

#ifdef __cplusplus
extern "C" {
#endif

int dengiooscript_python_init();

int dengiooscript_python_isinit();

void dengiooscript_python_terminate();

DENGIOO_EXPORT extern struct _inittab dengiooscript_python_inittab[];

DENGIOO_EXPORT int dengiooscript_python_compile(const char* src, const char* name, Script* script);

DENGIOO_EXPORT int dengiooscript_python_call(const Script* script, ScriptFunc func, PyObject* args);

#ifdef __cplusplus
}
#endif

#endif

