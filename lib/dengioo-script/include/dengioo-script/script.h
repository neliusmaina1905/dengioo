#ifndef SCRIPT_H
#define SCRIPT_H

#include <stddef.h>
#include "dengioo_config.h" //DENGIOO_SCRIPTING_PYTHON
#include "dengioo-utils/dynlib.h"
#include "dengioo-utils/macros.h"

#ifdef DENGIOO_SCRIPTING_PYTHON
#define PY_SSIZE_T_CLEAN
#include <Python.h>
#endif

typedef struct 
{
    const char* name;
    void* address;
    size_t size;
}NSLExports;

typedef enum
{
    DENGIOO_SCRIPT_TYPE_PYTHON = 1,
    DENGIOO_SCRIPT_TYPE_NSL
}ScriptType;

//NATIVE SCRIPT LIBRARY types
typedef DynLib NSL;
typedef int (*nslfunc)(void*);

typedef struct
{
    ScriptType type;

    nslfunc nsl_start;
    nslfunc nsl_update;
    nslfunc nsl_terminate;

#ifdef DENGIOO_SCRIPTING_PYTHON
    PyObject* bytecode;
    PyObject* module;

    PyObject* fn_start;
    PyObject* fn_update;
#endif
}Script;

typedef enum
{
    DENGIOO_SCRIPT_FUNC_START,
    DENGIOO_SCRIPT_FUNC_UPDATE,
    DENGIOO_SCRIPT_FUNC_TERMINATE,
}ScriptFunc;

/* sidenote:
 * dengiooscript_[ call | compile | ... ] all get the appropriate function
 * by checking the script type. you can skip the check and directly call
 * the appropritate func if you know the script type. so for python you would
 * call dengiooscript_python_[call | compile | ...]. 
 * or dengiooscript_nsl_[call | compile | ...] if its NSL
 *
 * NSL is always available since it's just a shared library*/

#ifdef __cplusplus
extern "C" {
#endif

DENGIOO_EXPORT int dengiooscript_init();

DENGIOO_EXPORT int dengiooscript_isinit();

DENGIOO_EXPORT void dengiooscript_terminate();

int dengiooscript_compile(const char* src, const char* name, ScriptType type, Script* script);

DENGIOO_EXPORT int dengiooscript_call(const Script* script, ScriptFunc func, void* args);

int dengiooscript_isavailable(ScriptType type);

DENGIOO_EXPORT NSL dengiooscript_nsl_load(const char* file);

DENGIOO_EXPORT void dengiooscript_nsl_free(NSL nsl);

DENGIOO_EXPORT int dengiooscript_nsl_get_script(const char* name, Script* script, const NSL nsl);

int dengiooscript_nsl_call(const Script* script, ScriptFunc func, void* args);

nslfunc dengiooscript_nsl_get_func(const NSL nsl, const char* name);
#ifdef __cplusplus
}
#endif

#endif // SCRIPT_H
