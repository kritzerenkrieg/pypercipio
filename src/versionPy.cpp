#include <pybind11/stl.h> 
#include "sdk/version.h"

namespace py = pybind11;

void bind_version(pybind11::module_ &m) {
    m.def("GetVersionString", &GetVersionString, "Get full version string");
}