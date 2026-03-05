#include <pybind11/pybind11.h>
#include <pybind11/functional.h>
#include <sstream>
#include "sdk/cameraApiStatus.h"

namespace py = pybind11;

static const std::string CameraApiStatusCodeToString(const percipio::CameraApiStatusCode e)
{
    switch(e) {
        case percipio::CameraApiStatusCode::Success:                    return "\"Success\"";
        case percipio::CameraApiStatusCode::Failure:                    return "\"Failure\"";
        case percipio::CameraApiStatusCode::ArrayInfoInvalid:           return "\"ArrayInfoInvalid\"";
        case percipio::CameraApiStatusCode::ArrayInvalid:               return "\"ArrayInvalid\"";
        case percipio::CameraApiStatusCode::CalibrationInfoInvalid:     return "\"CalibrationInfoInvalid\"";
        case percipio::CameraApiStatusCode::CameraInvalid:              return "\"CameraInvalid\"";
        case percipio::CameraApiStatusCode::ComponentInvalid:           return "\"ComponentInvalid\"";
        case percipio::CameraApiStatusCode::DeviceInvalid:              return "\"DeviceInvalid\"";
        case percipio::CameraApiStatusCode::DeviceError:                return "\"DeviceError\"";
        case percipio::CameraApiStatusCode::DeviceIdle:                 return "\"DeviceIdle\"";
        case percipio::CameraApiStatusCode::DeviceBusy:                 return "\"DeviceBusy\"";
        case percipio::CameraApiStatusCode::DeviceLost:                 return "\"DeviceLost\"";
        case percipio::CameraApiStatusCode::DeviceInterfaceInvalid:     return "\"DeviceInterfaceInvalid\"";
        case percipio::CameraApiStatusCode::DeviceInterfaceTypeError:   return "\"DeviceInterfaceTypeError\"";
        case percipio::CameraApiStatusCode::DeviceInfoInvalid:          return "\"DeviceInfoInvalid\"";
        case percipio::CameraApiStatusCode::FeatureInvalid:             return "\"FeatureInvalid\"";
        case percipio::CameraApiStatusCode::FeatureInfoInvalid:         return "\"FeatureInfoInvalid\"";
        case percipio::CameraApiStatusCode::FeatureTypeError:           return "\"FeatureTypeError\"";
        case percipio::CameraApiStatusCode::FrameInvalid:               return "\"FrameInvalid\"";
        case percipio::CameraApiStatusCode::FrameMetadataInvalid:       return "\"FrameMetadataInvalid\"";
        case percipio::CameraApiStatusCode::FrameBufferInvalid:         return "\"FrameBufferInvalid\"";
        case percipio::CameraApiStatusCode::FrameBufferConsumerInvalid: return "\"FrameBufferConsumerInvalid\"";
        case percipio::CameraApiStatusCode::FrameSetInvalid:            return "\"FrameSetInvalid\"";
        case percipio::CameraApiStatusCode::FrameSetStreamInvalid:      return "\"FrameSetStreamInvalid\"";
        case percipio::CameraApiStatusCode::FrameSetConsumerInvalid:    return "\"FrameSetConsumerInvalid\"";
        case percipio::CameraApiStatusCode::TriggerModeError:           return "\"TriggerModeError\"";
        case percipio::CameraApiStatusCode::NotExist:                   return "\"NotExist\"";
        case percipio::CameraApiStatusCode::NotImplemented:             return "\"NotImplemented\"";
        case percipio::CameraApiStatusCode::NotPermitted:               return "\"NotPermitted\"";
        case percipio::CameraApiStatusCode::NotSupported:               return "\"NotSupported\"";
        case percipio::CameraApiStatusCode::OutOfMemory:                return "\"OutOfMemory\"";
        case percipio::CameraApiStatusCode::OutOfIndexRange:            return "\"OutOfIndexRange\"";
        case percipio::CameraApiStatusCode::OutOfValueRange:            return "\"OutOfValueRange\"";
        case percipio::CameraApiStatusCode::ParameterInvalid:           return "\"ParameterInvalid\"";
        case percipio::CameraApiStatusCode::StructureInfoInvalid:       return "\"StructureInfoInvalid\"";
        case percipio::CameraApiStatusCode::StructureInvalid:           return "\"StructureInvalid\"";
        case percipio::CameraApiStatusCode::Timeout:                    return "\"Timeout\"";
        case percipio::CameraApiStatusCode::ValueInvalid:               return "\"ValueInvalid\"";
        case percipio::CameraApiStatusCode::ValueTypeError:             return "\"ValueTypeError\"";
        case percipio::CameraApiStatusCode::ValueInfoInvalid:           return "\"ValueInfoInvalid\"";
        case percipio::CameraApiStatusCode::NullCameraHandle:           return "\"NullCameraHandle\"";
        case percipio::CameraApiStatusCode::UserSetIsFull:              return "\"UserSetIsFull\"";
        default :                                                       return "\"Error: Undefined enum value\"";
    }
}

static const std::string CameraApiStatusToString(percipio::CameraApiStatus& c)
{
    std::ostringstream oss;

    percipio::CameraApiStatusCode _code = c.code();
    oss << "{\"code\":"      << CameraApiStatusCodeToString(_code) <<
                ",\"message\":"   << "\"" << c.message() << "\"" << "}";
    return oss.str();
}

void bind_cameraApiStatus(pybind11::module_ &m) {

    auto percipio = m.def_submodule("percipio", "percipio namespace");
    
    //Bind CameraApiStatusCode
    py::enum_<percipio::CameraApiStatusCode>(percipio, "CameraApiStatusCode", py::arithmetic())
        .value("Success", percipio::CameraApiStatusCode::Success)
        .value("Failure", percipio::CameraApiStatusCode::Failure)
        .value("ArrayInfoInvalid", percipio::CameraApiStatusCode::ArrayInfoInvalid)
        .value("ArrayInvalid", percipio::CameraApiStatusCode::ArrayInvalid)
        .value("CalibrationInfoInvalid", percipio::CameraApiStatusCode::CalibrationInfoInvalid)
        .value("CameraInvalid", percipio::CameraApiStatusCode::CameraInvalid)
        .value("ComponentInvalid", percipio::CameraApiStatusCode::ComponentInvalid)
        .value("DeviceInvalid", percipio::CameraApiStatusCode::DeviceInvalid)
        .value("DeviceError", percipio::CameraApiStatusCode::DeviceError)
        .value("DeviceIdle", percipio::CameraApiStatusCode::DeviceIdle)
        .value("DeviceBusy", percipio::CameraApiStatusCode::DeviceBusy)
        .value("DeviceLost", percipio::CameraApiStatusCode::DeviceLost)
        .value("DeviceInterfaceInvalid", percipio::CameraApiStatusCode::DeviceInterfaceInvalid)
        .value("DeviceInterfaceTypeError", percipio::CameraApiStatusCode::DeviceInterfaceTypeError)
        .value("DeviceInfoInvalid", percipio::CameraApiStatusCode::DeviceInfoInvalid)
        .value("FeatureInvalid", percipio::CameraApiStatusCode::FeatureInvalid)
        .value("FeatureInfoInvalid", percipio::CameraApiStatusCode::FeatureInfoInvalid)
        .value("FeatureTypeError", percipio::CameraApiStatusCode::FeatureTypeError)
        .value("FrameInvalid", percipio::CameraApiStatusCode::FrameInvalid)
        .value("FrameMetadataInvalid", percipio::CameraApiStatusCode::FrameMetadataInvalid)
        .value("FrameBufferInvalid", percipio::CameraApiStatusCode::FrameBufferInvalid)
        .value("FrameBufferConsumerInvalid", percipio::CameraApiStatusCode::FrameBufferConsumerInvalid)
        .value("FrameSetInvalid", percipio::CameraApiStatusCode::FrameSetInvalid)
        .value("FrameSetStreamInvalid", percipio::CameraApiStatusCode::FrameSetStreamInvalid)
        .value("FrameSetConsumerInvalid", percipio::CameraApiStatusCode::FrameSetConsumerInvalid)
        .value("TriggerModeError", percipio::CameraApiStatusCode::TriggerModeError)
        .value("NotExist", percipio::CameraApiStatusCode::NotExist)
        .value("NotImplemented", percipio::CameraApiStatusCode::NotImplemented)
        .value("NotPermitted", percipio::CameraApiStatusCode::NotPermitted)
        .value("NotSupported", percipio::CameraApiStatusCode::NotSupported)
        .value("OutOfMemory", percipio::CameraApiStatusCode::OutOfMemory)
        .value("OutOfIndexRange", percipio::CameraApiStatusCode::OutOfIndexRange)
        .value("OutOfValueRange", percipio::CameraApiStatusCode::OutOfValueRange)
        .value("ParameterInvalid", percipio::CameraApiStatusCode::ParameterInvalid)
        .value("StructureInfoInvalid", percipio::CameraApiStatusCode::StructureInfoInvalid)
        .value("StructureInvalid", percipio::CameraApiStatusCode::StructureInvalid)
        .value("Timeout", percipio::CameraApiStatusCode::Timeout)
        .value("ValueInvalid", percipio::CameraApiStatusCode::ValueInvalid)
        .value("ValueTypeError", percipio::CameraApiStatusCode::ValueTypeError)
        .value("ValueInfoInvalid", percipio::CameraApiStatusCode::ValueInfoInvalid)
        .value("NullCameraHandle", percipio::CameraApiStatusCode::NullCameraHandle)
        .value("UserSetIsFull", percipio::CameraApiStatusCode::UserSetIsFull)
        .export_values()
        .def("__str__", &CameraApiStatusCodeToString)
        .def("__repr__", &CameraApiStatusCodeToString);
        
    // Bind CameraApiStatus
    py::class_<percipio::CameraApiStatus>(percipio, "CameraApiStatus")
        .def(py::init<>())
        .def(py::init<percipio::CameraApiStatusCode, const std::string&>(), 
             py::arg("code"), py::arg("message") = "")
			 
        .def("IsSuccess", &percipio::CameraApiStatus::IsSuccess,
            "Determine if successful")

        .def("code", &percipio::CameraApiStatus::code,
            "Get status code")

        .def("message", &percipio::CameraApiStatus::message,
            "Get status description")

        .def("__bool__", [](percipio::CameraApiStatus& self) { return self.IsSuccess(); })

        .def("__str__", &CameraApiStatusToString)
        .def("__repr__", &CameraApiStatusToString);
    /*
    percipio.attr("Success") = percipio::Success;
    percipio.attr("Failure") = percipio::Failure;
	percipio.attr("ArrayInfoInvalid") = percipio::ArrayInfoInvalid;
	percipio.attr("ArrayInvalid") = percipio::ArrayInvalid;
	percipio.attr("CalibrationInfoInvalid") = percipio::CalibrationInfoInvalid;
	percipio.attr("CameraInvalid") = percipio::CameraInvalid;
	percipio.attr("ComponentInvalid") = percipio::ComponentInvalid;
	percipio.attr("DeviceInvalid") = percipio::DeviceInvalid;
	percipio.attr("DeviceError") = percipio::DeviceError;
	percipio.attr("DeviceIdle") = percipio::DeviceIdle;
	percipio.attr("DeviceBusy") = percipio::DeviceBusy;
	percipio.attr("DeviceLost") = percipio::DeviceLost;
	percipio.attr("DeviceInterfaceInvalid") = percipio::DeviceInterfaceInvalid;
	percipio.attr("DeviceInterfaceTypeError") = percipio::DeviceInterfaceTypeError;
	percipio.attr("DeviceInfoInvalid") = percipio::DeviceInfoInvalid;
	percipio.attr("FeatureInvalid") = percipio::FeatureInvalid;
	percipio.attr("FeatureInfoInvalid") = percipio::FeatureInfoInvalid;
	percipio.attr("FeatureTypeError") = percipio::FeatureTypeError;
	percipio.attr("FrameInvalid") = percipio::FrameInvalid;
	percipio.attr("FrameMetadataInvalid") = percipio::FrameMetadataInvalid;
	percipio.attr("FrameBufferInvalid") = percipio::FrameBufferInvalid;
	percipio.attr("FrameBufferConsumerInvalid") = percipio::FrameBufferConsumerInvalid;
	percipio.attr("FrameSetInvalid") = percipio::FrameSetInvalid;
	percipio.attr("FrameSetStreamInvalid") = percipio::FrameSetStreamInvalid;
	percipio.attr("FrameSetConsumerInvalid") = percipio::FrameSetConsumerInvalid;
	percipio.attr("TriggerModeError") = percipio::TriggerModeError;
	percipio.attr("NotExist") = percipio::NotExist;
	percipio.attr("NotImplemented") = percipio::NotImplemented;
	percipio.attr("NotPermitted") = percipio::NotPermitted;
	percipio.attr("NotSupported") = percipio::NotSupported;
	percipio.attr("OutOfMemory") = percipio::OutOfMemory;
	percipio.attr("OutOfIndexRange") = percipio::OutOfIndexRange;
	percipio.attr("OutOfValueRange") = percipio::OutOfValueRange;
	percipio.attr("ParameterInvalid") = percipio::ParameterInvalid;
	percipio.attr("StructureInfoInvalid") = percipio::StructureInfoInvalid;
	percipio.attr("StructureInvalid") = percipio::StructureInvalid;
	percipio.attr("Timeout") = percipio::Timeout;
	percipio.attr("ValueInvalid") = percipio::ValueInvalid;
	percipio.attr("ValueTypeError") = percipio::ValueTypeError;
	percipio.attr("ValueInfoInvalid") = percipio::ValueInfoInvalid;
    percipio.attr("NullCameraHandle") = percipio::NullCameraHandle;
    percipio.attr(""UserSetIsFull") = percipio::UserSetIsFull;
    */
}