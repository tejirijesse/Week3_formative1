#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include <stdlib.h>
#include <time.h>

static double clamp(double v, double lo, double hi){ return v<lo?lo:(v>hi?hi:v); }

static PyObject* py_read_sensors(PyObject* self, PyObject* args) {
    static int seeded = 0;
    static double t = 24.0, h = 55.0, b = 100.0;
    if (!seeded) { srand((unsigned)time(NULL)); seeded = 1; }
    t = clamp(t + ((rand()%101 - 50)/100.0), 18.0, 35.0);
    h = clamp(h + ((rand()%101 - 50)/80.0), 30.0, 90.0);
    b = clamp(b - 0.2 + ((rand()%21 - 10)/100.0), 10.0, 100.0);
    return Py_BuildValue("(d,d,d)", t, h, b);
}

static PyMethodDef Methods[] = {
    {"read_sensors", py_read_sensors, METH_NOARGS, "read tuple"},
    {NULL, NULL, 0, NULL}
};

static struct PyModuleDef moduledef = {
    PyModuleDef_HEAD_INIT, "sensors", "m", -1, Methods
};

PyMODINIT_FUNC PyInit_sensors(void) { return PyModule_Create(&moduledef); }
