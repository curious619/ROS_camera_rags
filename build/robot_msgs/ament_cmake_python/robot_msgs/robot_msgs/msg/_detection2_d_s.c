// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from robot_msgs:msg/Detection2D.idl
// generated code does not contain a copyright notice
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
#include <Python.h>
#include <stdbool.h>
#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "numpy/ndarrayobject.h"
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif
#include "rosidl_runtime_c/visibility_control.h"
#include "robot_msgs/msg/detail/detection2_d__struct.h"
#include "robot_msgs/msg/detail/detection2_d__functions.h"


ROSIDL_GENERATOR_C_EXPORT
bool robot_msgs__msg__detection2_d__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[41];
    {
      char * class_name = NULL;
      char * module_name = NULL;
      {
        PyObject * class_attr = PyObject_GetAttrString(_pymsg, "__class__");
        if (class_attr) {
          PyObject * name_attr = PyObject_GetAttrString(class_attr, "__name__");
          if (name_attr) {
            class_name = (char *)PyUnicode_1BYTE_DATA(name_attr);
            Py_DECREF(name_attr);
          }
          PyObject * module_attr = PyObject_GetAttrString(class_attr, "__module__");
          if (module_attr) {
            module_name = (char *)PyUnicode_1BYTE_DATA(module_attr);
            Py_DECREF(module_attr);
          }
          Py_DECREF(class_attr);
        }
      }
      if (!class_name || !module_name) {
        return false;
      }
      snprintf(full_classname_dest, sizeof(full_classname_dest), "%s.%s", module_name, class_name);
    }
    assert(strncmp("robot_msgs.msg._detection2_d.Detection2D", full_classname_dest, 40) == 0);
  }
  robot_msgs__msg__Detection2D * ros_message = _ros_message;
  {  // class_id
    PyObject * field = PyObject_GetAttrString(_pymsg, "class_id");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->class_id = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // conf
    PyObject * field = PyObject_GetAttrString(_pymsg, "conf");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->conf = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // xn
    PyObject * field = PyObject_GetAttrString(_pymsg, "xn");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->xn = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // yn
    PyObject * field = PyObject_GetAttrString(_pymsg, "yn");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->yn = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // depth_m
    PyObject * field = PyObject_GetAttrString(_pymsg, "depth_m");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->depth_m = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // yaw_img
    PyObject * field = PyObject_GetAttrString(_pymsg, "yaw_img");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->yaw_img = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * robot_msgs__msg__detection2_d__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of Detection2D */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("robot_msgs.msg._detection2_d");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "Detection2D");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  robot_msgs__msg__Detection2D * ros_message = (robot_msgs__msg__Detection2D *)raw_ros_message;
  {  // class_id
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->class_id);
    {
      int rc = PyObject_SetAttrString(_pymessage, "class_id", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // conf
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->conf);
    {
      int rc = PyObject_SetAttrString(_pymessage, "conf", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // xn
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->xn);
    {
      int rc = PyObject_SetAttrString(_pymessage, "xn", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // yn
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->yn);
    {
      int rc = PyObject_SetAttrString(_pymessage, "yn", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // depth_m
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->depth_m);
    {
      int rc = PyObject_SetAttrString(_pymessage, "depth_m", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // yaw_img
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->yaw_img);
    {
      int rc = PyObject_SetAttrString(_pymessage, "yaw_img", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
