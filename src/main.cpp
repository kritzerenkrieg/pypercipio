#include <pybind11/pybind11.h>
#include <pybind11/functional.h>

//#include <pybind11/smart_holder.h>

//#include "ucv/base/refPtr.h"

namespace py = pybind11;

//void bind_ChannelManager(pybind11::module_& m);
//void bind_cameraCapture(pybind11::module_& m);

void bind_version(pybind11::module_ &m);

void bind_cameraApiStatus(pybind11::module_ &m);
void bind_cameraDefines(pybind11::module_ &m);

void bind_value(pybind11::module_ &m);
void bind_feature(pybind11::module_ &m);

void bind_Camera(pybind11::module_ &m);

void bind_CameraUtils(pybind11::module_ &m);

void bind_userSetManager(pybind11::module_ &m);

void bind_depthProc(pybind11::module_ &m);

PYBIND11_MODULE(TyCameraPy, m) {
    bind_version(m);
    
    bind_cameraApiStatus(m);
    bind_cameraDefines(m);

    bind_value(m);
    bind_feature(m);

    bind_Camera(m);

    bind_CameraUtils(m);

    bind_userSetManager(m);

    bind_depthProc(m);
}