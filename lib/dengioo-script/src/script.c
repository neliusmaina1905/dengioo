#include "dengioo-script/script.h"

#include <stdio.h>
#include <string.h> //strdup, memset

#include "dengioo-utils/logging.h"

#ifdef DENGIOO_ANDROID
#include "dengioo-utils/platform/android.h"
#endif
#ifdef DENGIOO_SCRIPTING_PYTHON //init table for main python module
#include "dengioo-script/python/python.h"
#endif

DENGIOO_EXPORT int dengiooscript_init()
{
#ifdef DENGIOO_SCRIPTING_PYTHON
    return dengiooscript_python_init();
#endif

    //no scripting lang found;
    dengiooutils_logging_log("WARNING::Could not find a valid scripting library. Non-native scripting not initialized");
    return 0;
}

DENGIOO_EXPORT int dengiooscript_isinit()
{
#ifdef DENGIOO_SCRIPTING_PYTHON
    return dengiooscript_python_isinit();
#else
    return 0;
#endif
}

DENGIOO_EXPORT void dengiooscript_terminate()
{
#ifdef DENGIOO_SCRIPTING_PYTHON
    dengiooscript_python_terminate();
#endif
}

int dengiooscript_compile(const char* src, const char* name, ScriptType type, Script* script)
{
    if(type == DENGIOO_SCRIPT_TYPE_PYTHON)
    {
        #ifdef DENGIOO_SCRIPTING_PYTHON
        return dengiooscript_python_compile(src, name, script);
        #else
        dengiooutils_logging_log("ERROR::Script %s not compiled. Python was not linked at build", name);
        return 0;
        #endif
    }else if(type == DENGIOO_SCRIPT_TYPE_NSL)
    {
        dengiooutils_logging_log("WARNING::Why are you compiling an NSL library?");
        return 0;
    }
    {
        dengiooutils_logging_log("ERROR::Unknown script type");
        return 0;
    }
}

DENGIOO_EXPORT int dengiooscript_call(const Script* script, ScriptFunc func, void* args)
{
    if(script->type == DENGIOO_SCRIPT_TYPE_PYTHON)
    {
        #ifdef DENGIOO_SCRIPTING_PYTHON
        return dengiooscript_python_call(script, func, args);
        #else
        dengiooutils_logging_log("ERROR::Script not callable. Python was not linked at build");
        return 0;
        #endif
    }else if(script->type == DENGIOO_SCRIPT_TYPE_NSL)
    {
        return dengiooscript_nsl_call(script, func, args);
    }else{
        dengiooutils_logging_log("ERROR::Unknown script type");
        return 0;
    }
}

int dengiooscript_isavailable(ScriptType type)
{
    if(type == DENGIOO_SCRIPT_TYPE_PYTHON)
    {
        #ifdef DENGIOO_SCRIPTING_PYTHON
        return 1;
        #else
        return 0;
        #endif
    }else if(type == DENGIOO_SCRIPT_TYPE_NSL)
    {
        return 1;
    }else{
        dengiooutils_logging_log("ERROR::Unknown script type");
        return 0;
    }
}

DENGIOO_EXPORT NSL dengiooscript_nsl_load(const char* file)
{
#ifndef BUILD_SHARED_LIBS
    dengiooutils_logging_log("WARNING::Using NSL when static linking is extremely dangerous and may cause crash and incosistencies between upstream libraries and nsl. please recompile with -DBUILD_SHARED_LIBS=ON");
#endif
    NSL load = dengiooutils_dynlib_open(file);
    if(!load)
    {
        dengiooutils_logging_log("ERROR::Cannot load NSL [%s]", file);
    }
    return load;
}

DENGIOO_EXPORT void dengiooscript_nsl_free(NSL nsl)
{
    dengiooutils_dynlib_close(nsl);
}

nslfunc dengiooscript_nsl_get_func(const NSL nsl, const char* name)
{
    return dengiooutils_dynlib_get_sym(nsl, name);;
}

DENGIOO_EXPORT int dengiooscript_nsl_get_script(const char* name, Script* script, const NSL nsl)
{
    memset(script, 0, sizeof(Script));
    char buf[256];
    snprintf(buf, sizeof(buf), "%s_start",name);
    script->nsl_start = dengiooscript_nsl_get_func(nsl, buf);
    snprintf(buf, sizeof(buf), "%s_update",name);
    script->nsl_update = dengiooscript_nsl_get_func(nsl, buf);
    snprintf(buf, sizeof(buf), "%s_terminate",name);
    script->nsl_terminate = dengiooscript_nsl_get_func(nsl, buf);
    if(script->nsl_start || script->nsl_update)
    {
        script->type = DENGIOO_SCRIPT_TYPE_NSL;
        return 1;
    }else
    {
        dengiooutils_logging_log("WARNING::NSL has no script [%s] with start or update", name);
        return 0;
    }
}

int dengiooscript_nsl_call(const Script* script, ScriptFunc func, void* args)
{
    int nsl_call = 0;
    if(func == DENGIOO_SCRIPT_FUNC_START)
    {
        if(script->nsl_start)
            nsl_call = script->nsl_start(args);
    }else if(func == DENGIOO_SCRIPT_FUNC_UPDATE)
    {
        if(script->nsl_update)
            nsl_call = script->nsl_update(args);
    }else if(func == DENGIOO_SCRIPT_FUNC_TERMINATE)
    {
        if(script->nsl_terminate)
            nsl_call = script->nsl_terminate(args);
    }
    return nsl_call;
}
