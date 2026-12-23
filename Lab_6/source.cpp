#include <Python.h>
#include <ctime>
#include <vector>

static PyObject* subList_sub(PyObject* self, PyObject* args) {
    PyObject* list1;
    PyObject* list2;

    if (!PyArg_ParseTuple(args, "OO", &list1, &list2))
        return NULL;

    long length = PyList_Size(list1);

    std::vector<long> result(length);

    clock_t start_time = clock();

    for (long i = 0; i < length; i++) {
        long a = PyLong_AsLong(PyList_GetItem(list1, i));
        long b = PyLong_AsLong(PyList_GetItem(list2, i));
        result[i] = a - b;
    }

    clock_t end_time = clock(); 
    double elapsed_time = double(end_time - start_time) / CLOCKS_PER_SEC;

    return Py_BuildValue("d", elapsed_time);
}

static PyMethodDef subList_funcs[] = {
    {"sub", (PyCFunction)subList_sub, METH_VARARGS, "Subtract two lists"},
    {NULL, NULL, 0, NULL}
};

static struct PyModuleDef subList_module = {
    PyModuleDef_HEAD_INIT,
    "subList",
    "Module for subtracting two lists",
    -1,
    subList_funcs
};

PyMODINIT_FUNC PyInit_subList(void) {
    return PyModule_Create(&subList_module);
}