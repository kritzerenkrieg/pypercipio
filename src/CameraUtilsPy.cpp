#include <pybind11/stl.h> 
#include "sdk/CameraUtils.h"

namespace py = pybind11;

static std::vector<percipio::CameraInfo> DiscoverCameras()
{
    return percipio::CameraUtils::DiscoverCameras();
}

static void Init()
{
    percipio::CameraUtils::Init(false);
}

// 带bool参数的Init函数
static void InitWithParam(bool use_direct_call)
{
    percipio::CameraUtils::Init(use_direct_call);
}

void bind_CameraUtils(pybind11::module_ &m) {
    auto percipio = m.def_submodule("percipio", "Percipio namespace");

    auto CameraUtils = percipio.def_submodule("CameraUtils", "CameraUtils namespace");
        //CameraUtils.def("Init", &MyInit);
        CameraUtils.def("DiscoverCameras", &DiscoverCameras);
#if 0
        CameraUtils.def("Init", &percipio::CameraUtils::Init);
#else
        CameraUtils.def("Init", &Init);
#endif
        //CameraUtils.def("DiscoverCameras", &percipio::CameraUtils::DiscoverCameras);
        CameraUtils.def("SetIpAddress", 
                    static_cast<percipio::CameraApiStatus(*)(const percipio::CameraInfo&, const std::string&, const std::string&, const std::string&)>(
                        &percipio::CameraUtils::SetIpAddress),
                    py::arg("camera_info"),
                    py::arg("ip"),
                    py::arg("mask") = "",
                    py::arg("gateway") = "");

        CameraUtils.def("SetIpAddress", 
                    static_cast<percipio::CameraApiStatus(*)(const std::string&, const std::string&, const std::string&, const std::string&)>(
                        &percipio::CameraUtils::SetIpAddress),
                    py::arg("mac"),
                    py::arg("ip"),
                    py::arg("mask") = "",
                    py::arg("gateway") = "");

        CameraUtils.def("SetIpToDynamic", 
                    static_cast<percipio::CameraApiStatus(*)(const percipio::CameraInfo&)>(
                        &percipio::CameraUtils::SetIpToDynamic),
                    py::arg("camera_info"));

        CameraUtils.def("SetIpToDynamic", 
                    static_cast<percipio::CameraApiStatus(*)(const std::string&)>(
                        &percipio::CameraUtils::SetIpToDynamic),
                    py::arg("mac"));
}