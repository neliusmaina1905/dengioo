#include "dengioo-script/python/python.h"
#include "dengioo-script/script.h"
#include "dengioo-utils/logging.h"
#include "pylifecycle.h"
#ifndef DENGIOO_USE_SYSTEM_PYTHON
#include "dengioo-utils/os.h"
#include "dengioo-utils/filesys.h"
#include "dengioo-utils/stream.h"
#include "dengioo-utils/zipread.h"
#endif

extern PyObject* PyInit_inpt(); //input_mod
extern PyObject* PyInit_timer(); //timer_mod
extern PyObject* PyInit_logging(); //logging_mod
extern PyObject* PyInit_filesys(); //filesys_mod

extern PyObject* PyInit_common(); //common_mod
extern PyObject* PyInit_scene(); //scene_mod
                               //
extern unsigned char importhook_py[];
PyObject* dengiooinit(PyObject* self, PyObject* args)
{
    const char* famouswords = "Hello World!";
    printf("%s\n", famouswords);
    return PyUnicode_FromString(famouswords);
}

PyMethodDef DengiooInitMethod[]=
{
    { "__init__", dengiooinit, METH_VARARGS, "Returns and prints some famous words" },
    { NULL, NULL, 0, NULL}
};

PyModuleDef dengioo =
{
    PyModuleDef_HEAD_INIT,
    "dengioo",
    "Dengioo scripting",
    -1,
    DengiooInitMethod
};


PyMODINIT_FUNC PyInit_dengioo()
{
    PyObject* mod = PyModule_Create(&dengioo);
    PyModule_AddObject(mod, "__path__", Py_BuildValue("()"));
    return mod;
}

struct _inittab dengiooscript_python_inittab[] = 
{
    {"dengioo", PyInit_dengioo},
    {"dengioo.inpt", PyInit_inpt},
    {"dengioo.timer", PyInit_timer},
    {"dengioo.logging", PyInit_logging},
    {"dengioo.filesys", PyInit_filesys},
    {"dengioo.common", PyInit_common},
    {"dengioo.scene", PyInit_scene},
    {0, 0}
};

DENGIOO_EXPORT int dengiooscript_python_compile(const char* src, const char* name, Script* script)
{
    memset(script, 0, sizeof(Script));
    PyObject* py_builtins = NULL,* py_compiler = NULL;
    py_builtins = PyEval_GetBuiltins();
    py_compiler = PyDict_GetItemString(py_builtins, "compile");
    PyObject* bytecode = PyObject_CallFunction(py_compiler,"sss",
                                                src, name, "exec");
    if(!bytecode)
    {
        dengiooutils_logging_log("ERROR::failed to compile script %s", name);
        PyErr_Print();
        return 0;
    }

    PyObject* module = NULL,* fn_start = NULL,* fn_update;
    module =  PyImport_ExecCodeModule(name, bytecode);
    if(!module)
    {
        dengiooutils_logging_log("ERROR::failed to import script %s", name);
        PyErr_Print();
        return 0;
    }else
    {
        script->bytecode = bytecode;
        script->module = module;

        fn_start = PyObject_GetAttrString(module, "start");
        PyErr_Clear();
        if(fn_start)
            script->fn_start = fn_start;

        fn_update = PyObject_GetAttrString(module, "update");
        PyErr_Clear();
        if(fn_update)
            script->fn_update = fn_update;
    }

    script->type = DENGIOO_SCRIPT_TYPE_PYTHON;

    return 1;
}

int dengiooscript_python_isinit()
{
    return Py_IsInitialized();
}

void dengiooscript_python_terminate()
{
    Py_FinalizeEx();
}

int dengiooscript_python_init()
{
    int usingbootstrap = 0;
#ifndef DENGIOO_USE_SYSTEM_PYTHON
    //Py_DontWriteBytecodeFlag = 1;
    Py_NoSiteFlag = 1;
    //Py_IgnoreEnvironmentFlag = 1;
    //Py_InteractiveFlag = 0;
    //Py_IsolatedFlag = 1;

    char boostrap[8192];
    snprintf(boostrap, sizeof(boostrap),
            "%s/python_bootstrap/%s",
            dengiooutils_filesys_get_filesdir_dengioo(),DENGIOO_VERSION);

    if(!dengiooutils_os_direxist(boostrap))
    {
        char* bootstrapfix = strdup(boostrap);

        static const char* bootstrap_zip_file = "scripts/bootstrap.zip";
        Stream bootstrap_zip_stream;
        int streamok;
#if defined(DENGIOO_ANDROID)
        streamok = dengiooutils_stream_new(bootstrap_zip_file,
                DENGIOOUTILS_STREAM_TYPE_ANDROIDASSET, 
                DENGIOOUTILS_STREAM_MODE_READ,
                &bootstrap_zip_stream);
#else
        snprintf(boostrap, sizeof(boostrap), "%s/%s", dengiooutils_filesys_get_assetsdir(), bootstrap_zip_file);
        streamok = dengiooutils_stream_new(boostrap,
                DENGIOOUTILS_STREAM_TYPE_FILE, DENGIOOUTILS_STREAM_MODE_READ,
                &bootstrap_zip_stream);
#endif
        if(!streamok)
        {
            dengiooutils_logging_log("ERROR::Cannot open stream to %s", bootstrap_zip_file);
            free(bootstrapfix);
            return 0;
        }

        ZipRead bootstrap_zip_zipread;
        int stat = dengiooutils_zipread_load(&bootstrap_zip_stream, &bootstrap_zip_zipread);
        if(!stat)
        {
            dengiooutils_logging_log("ERROR::Cannot ZipRead %s", bootstrap_zip_file);
            free(bootstrapfix);
            return 0;
        }

        /* i know python can bootstrap from zip but using a filesystem path
         * does not need linking zlib to open zip file
         */
        stat = dengiooutils_zipread_decompress_zip(&bootstrap_zip_stream, &bootstrap_zip_zipread, bootstrapfix);
        if(!stat)
        {
            dengiooutils_logging_log("ERROR::Cannot extract %s to %s", bootstrap_zip_file, bootstrapfix);
            free(bootstrapfix);
            return 0;
        }

        dengiooutils_logging_log("TODO::Extracted bootstrap.zip to %s. %hu records processed", bootstrapfix, bootstrap_zip_zipread.eocdr.cd_records);

        dengiooutils_stream_destroy(&bootstrap_zip_stream);
        dengiooutils_zipread_free(&bootstrap_zip_zipread);

        snprintf(boostrap, sizeof(boostrap), "%s", bootstrapfix);

        free(bootstrapfix);
    }

    wchar_t* path = Py_DecodeLocale(boostrap, NULL);
    Py_SetPythonHome(path);
    Py_SetPath(path);
    PyMem_RawFree(path);

    if(usingbootstrap)
        dengiooutils_logging_log("INFO::initialzing python from bootstrap.zip. This might take some seconds...");
#endif

    if(PyImport_ExtendInittab(dengiooscript_python_inittab) == -1)
    {
        dengiooutils_logging_log("ERROR::Failed to import dengioo frozen modules. Out of MEMORY!");
        return 0;
    }

    Py_InitializeEx(0);
    if(Py_IsInitialized()){
        dengiooutils_logging_log("INFO::Using Python: %s", Py_GetVersion());
    }

    if(usingbootstrap)
        dengiooutils_logging_log("INFO::done!");
    //Import hook
    PyRun_SimpleString((const char*)importhook_py);

    /* OK PYTHON. I'LL DO IT MYSELF */
    size_t i = 0;
    while(1)
    {
        struct _inittab* tab = &dengiooscript_python_inittab[i];
        if(!tab->name)
            break;
        PyObject* ready = tab->initfunc();
        Py_DECREF(ready);
        i++;
    }

    return 1;
}

DENGIOO_EXPORT int dengiooscript_python_call(const Script* script, ScriptFunc func, PyObject* args)
{
    PyObject* callable = script->fn_start;
    PyObject* ret = NULL;
    if(func == DENGIOO_SCRIPT_FUNC_UPDATE)
        callable = script->fn_update;

    if(callable)
    {
        ret = PyObject_CallFunctionObjArgs(callable, args, NULL);
        PyErr_Print();
    }
    if(ret)
        return 1;
    else
        return 0;
}
