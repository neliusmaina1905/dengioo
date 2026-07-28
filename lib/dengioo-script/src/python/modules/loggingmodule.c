#include "dengioo-script/script.h"
#include "dengioo-utils/logging.h"

static PyObject* logging_log(PyObject* self, PyObject* args)
{
    char* str;
    if(!PyArg_ParseTuple(args, "s", &str))
    {
        PyErr_SetString(PyExc_TypeError, "Pass an already formatted string");
        return NULL;
    }
    dengiooutils_logging_log("%s", str);
    return Py_None;
}

static PyMethodDef DengiooLoggingModuleMethods[]=
{
    {"log", logging_log, METH_VARARGS, "Log a preformmatted string"},
    {NULL, NULL, 0, NULL},
};

static PyModuleDef dengioologging =
{
    PyModuleDef_HEAD_INIT,
    "logging",
    "Dengioo logging util",
    -1,
    DengiooLoggingModuleMethods
};

PyMODINIT_FUNC PyInit_logging()
{
    return PyModule_Create(&dengioologging);
}
