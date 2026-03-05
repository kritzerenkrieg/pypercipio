#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/complex.h>
#include <pybind11/functional.h>
#include <vector>
#include <stdexcept>
#include "sdk/camera.h"
#include <iostream>

namespace py = pybind11;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);

void bind_Camera(pybind11::module_ &m) {
    auto percipio = m.def_submodule("percipio", "Percipio namespace");

    py::class_<percipio::Camera>(percipio, "Camera")
        // default
        .def(py::init<>())

        // Shallow copy or deep copy?(Implementation based on the copy constructor)
        //
        .def("copy", [](const percipio::Camera& self) { return percipio::Camera(self); })
        //.def("__deepcopy__", [](const percipio::Camera& self, py::dict) { return percipio::Camera(self); })
        
        //Bind the assignment operator to Python's assign method
        //.def("assign", [](percipio::Camera& self, const percipio::Camera& other) {
        //    self = other;//operator=
        //    return self;
        //}, py::return_value_policy::copy)

        // Info
        .def("GetCameraInfo", [](percipio::Camera& self) {
            percipio::CameraInfo info;
            percipio::CameraApiStatus api_status = self.GetCameraInfo(info);
            return std::make_tuple(info, api_status);
        }, "Get Camera Information")

        // Connect/Disconnect
        .def("Connect", &percipio::Camera::Connect, 
             py::arg("session_key") = "", "Connect to Camera")
        .def("Disconnect", &percipio::Camera::Disconnect, "Disconnect Camera")
        
        // Get Status 
        .def("GetCameraState", [](percipio::Camera& self) {
            percipio::CameraState status;
            percipio::CameraApiStatus api_status = self.GetCameraState(status);
            return std::make_tuple(status, api_status);
        }, "Get Camera Status")
        
        // StartCapture
        .def("StartCapture", &percipio::Camera::StartCapture, "Start capture")

        // StopCapture
        .def("StopCapture", &percipio::Camera::StopCapture, "Stop capture")

        // Get Feature
        .def("GetFeature", [](percipio::Camera& self, const std::string& feature_name) {
            percipio::Feature feature;
            percipio::CameraApiStatus status = self.GetFeature(feature_name, feature);
            return std::make_tuple(feature, status);
        }, py::arg("feature_name"), "Get Specific Property")

        // Get All Features
        .def("GetAllFeatures", [](percipio::Camera& self) {
            std::vector<percipio::Feature> features;
            percipio::CameraApiStatus status = self.GetAllFeatures(features);
            return std::make_tuple(features, status);
        }, "Get All Property")

        // Trigger
        .def("FireSoftwareTrigger", &percipio::Camera::FireSoftwareTrigger,
            "Fire Software Trigger")

        // Get Image Modes
        .def("GetImageModes", [](percipio::Camera& self, const std::string& stream_id) {
            std::vector<percipio::ImageMode> modes;
            percipio::CameraApiStatus status = self.GetImageModes(stream_id, modes);
            return std::make_tuple(modes, status);
        }, py::arg("stream_id"), "Get Available Image Modes")

        .def("GetCurrentImageMode", [](percipio::Camera& self, const std::string& stream_id) {
            percipio::ImageMode mode;
            percipio::CameraApiStatus status = self.GetCurrentImageMode(stream_id, mode);
            return std::make_tuple(mode, status);
        }, py::arg("stream_id"), "Get Current Image Mode")

        .def("SetImageMode", &percipio::Camera::SetImageMode,
            py::arg("stream_id"), py::arg("mode"), "Set Image Mode")

        //HasSensor
        .def("HasSensor", [](percipio::Camera& self, const std::string& sensor_name) {
            bool has_sensor = false;
            percipio::CameraApiStatus status = self.HasSensor(sensor_name, has_sensor);
            return std::make_tuple(has_sensor, status);
        }, py::arg("sensor_name"), "Sensor Query")

        //IsSensorEnabled
        .def("IsSensorEnabled", [](percipio::Camera& self, const std::string& sensor_name) {
            bool is_enabled = false;
            percipio::CameraApiStatus status = self.IsSensorEnabled(sensor_name, is_enabled);
            return std::make_tuple(is_enabled, status);
        }, py::arg("sensor_name"), "Get Sensor Enable Status")

        //SetSensorEnabled
        .def("SetSensorEnabled", &percipio::Camera::SetSensorEnabled,
            py::arg("sensor_name"), py::arg("enable"), "Enable Sensor Status")

        // Distortion Correction Settings
        .def("SetUndistortionEnabled", &percipio::Camera::SetUndistortionEnabled,
            py::arg("stream_id"), py::arg("enable"), "Enable/Disable Distortion Correction")

        .def("IsMapDepthToColorEnabled", [](percipio::Camera& self) {
            bool enabled = false;
            percipio::CameraApiStatus status = self.IsMapDepthToColorEnabled(enabled);
            return std::make_tuple(enabled, status);
        }, "Get whether map depth to color is enabled")

        .def("SetMapDepthToColorEnabled", &percipio::Camera::SetMapDepthToColorEnabled,
            py::arg("enable"), "Enable or disable map depth to color")

        // User Configuration Management
        .def("GetUserSetManager", &percipio::Camera::GetUserSetManager,
            py::return_value_policy::copy, "Get User Configuration Manager")

        .def("RegisterFrameSetCallback",
            [](percipio::Camera& self, std::function<void(const percipio::FrameSet&)> callback) {
                self.RegisterFrameSetCallback(callback);
        }, py::arg("callback"), "Register Frame Callback")

        .def("RegisterCameraEventCallback",
            [](percipio::Camera& self, std::function<void(percipio::CameraEventCode, int)> callback) {
                self.RegisterCameraEventCallback(callback);
            }, py::arg("callback"), "Register Camera Event Callback")

        .def("RegisterFeaturesChangedCallback",
            [](percipio::Camera& self, std::function<void(const std::vector<percipio::Feature>&)> callback) {
                self.RegisterFeaturesChangedCallback(callback);
            }, py::arg("callback"), "Register Property Change Callback");

    auto CameraFactory = percipio.def_submodule("CameraFactory", "CameraFactory namespace");

    CameraFactory.def("GetCameraBySerialNumber", 
                    static_cast<percipio::Camera(*)(std::string)>(
                        &percipio::CameraFactory::GetCameraBySerialNumber),
                    py::arg("serial_number"));

    CameraFactory.def("GetCameraByIpAddress", 
                    static_cast<percipio::Camera(*)(std::string)>(
                        &percipio::CameraFactory::GetCameraByIpAddress),
                    py::arg("ip_address"));

    CameraFactory.def("GetCameraByCameraInfo", 
                    static_cast<percipio::Camera(*)(const percipio::CameraInfo&)>(
                        &percipio::CameraFactory::GetCameraByCameraInfo),
                    py::arg("camera_info"));

}
