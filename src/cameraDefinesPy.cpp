#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>
#include <pybind11/stl.h>
#include <sstream>
#include "sdk/cameraDefines.h"

namespace py = pybind11;

static py::array_t<uint8_t> image_to_numpy(percipio::Image& img) {
    size_t num_channels = 1;
    py::dtype dt = py::dtype::of<uint8_t>();
    size_t pixel_size = 1;

    switch (img.pixel_format()) {
        case percipio::PixelFormat::GRAY8:
            dt = py::dtype::of<uint8_t>();
            pixel_size = 1;
            break;
        case percipio::PixelFormat::GRAY16:
            dt = py::dtype::of<uint16_t>();
            pixel_size = 2;
            break;
        case percipio::PixelFormat::RGB24:
            dt = py::dtype::of<uint8_t>();
            pixel_size = 3;
            num_channels = 3;
            break;
        case percipio::PixelFormat::DEPTH16:
            dt = py::dtype::of<uint16_t>();
            pixel_size = 2;
            break;
        case percipio::PixelFormat::DEPTH32F:
            dt = py::dtype::of<float>();
            pixel_size = 4;
            break;
        case percipio::PixelFormat::PointCloud:
            dt = py::dtype::of<float>();
            pixel_size = 12;
            break;
        case percipio::PixelFormat::GRAY32F:
            dt = py::dtype::of<float>();
            pixel_size = 4;
            break;

        default:
            throw std::runtime_error("Unsupported pixel format");
    }

    std::vector<size_t> shape = {static_cast<size_t>(img.height()), 
                                static_cast<size_t>(img.width())};
    if (num_channels > 1) {
        shape.push_back(num_channels);
    }

    std::vector<size_t> strides = {img.width() * pixel_size, 
                                   pixel_size};
    if (num_channels > 1) {
        strides = {img.width() * pixel_size, 
                   pixel_size, 
                   1};
    }

    return py::array_t<uint8_t>(
        py::buffer_info(
            const_cast<uint8_t*>(img.data()),  // data pointer
            sizeof(uint8_t),                   // element size
            py::format_descriptor<uint8_t>::format(), // format
            shape.size(),                      // shape size
            shape,                             // shape
            strides                            // stride
        ),
        py::cast(img)
    );
}

static const std::string CameraStatusToString(const percipio::CameraState e)
{
    switch(e) {
        case percipio::CameraState::NotFound:      return "\"NotFound\"";
        case percipio::CameraState::Occupied:      return "\"Occupied\"";
		case percipio::CameraState::Opened:        return "\"Opened\"";
		case percipio::CameraState::Closed:        return "\"Closed\"";
		case percipio::CameraState::Capturing:     return "\"Capturing\"";
        case percipio::CameraState::Offlined:      return "\"Offlined\"";
        case percipio::CameraState::Error:         return "\"Error\"";
        default:                                   return "\"Error: Undefined enum value\"";
    }
}

static const std::string InterfaceTypeToString(const percipio::InterfaceType e)
{
    switch(e) {
        case percipio::InterfaceType::Unknown:      return "\"Unknown\"";
		case percipio::InterfaceType::USB:          return "\"USB\"";
		case percipio::InterfaceType::Network:      return "\"Network\"";
        default:                                    return "\"Error: Undefined enum value\"";
    }
}

static const std::string RawPixelFormatToString(const percipio::RawPixelFormat e)
{
    switch(e) {
        case  percipio::RawPixelFormat::Undefined:                          return "\"Undefined\"";
        case  percipio::RawPixelFormat::Mono:                               return "\"Mono\"";
        case  percipio::RawPixelFormat::Bayer8GB:                           return "\"Bayer8GB\"";
        case  percipio::RawPixelFormat::Bayer8BG:                           return "\"Bayer8BG\"";
        case  percipio::RawPixelFormat::Bayer8GR:                           return "\"Bayer8GR\"";
        case  percipio::RawPixelFormat::Bayer8RG:                           return "\"Bayer8RG\"";
        case  percipio::RawPixelFormat::Bayer8GRBG:                         return "\"Bayer8GRBG\"";
        case  percipio::RawPixelFormat::Bayer8RGGB:                         return "\"Bayer8RGGB\"";
        case  percipio::RawPixelFormat::Bayer8GBRG:                         return "\"Bayer8GBRG\"";
        case  percipio::RawPixelFormat::Bayer8BGGR:                         return "\"Bayer8BGGR\"";
        case  percipio::RawPixelFormat::CSIMono10:                          return "\"CSIMono10\"";
        case  percipio::RawPixelFormat::CSIBayer10GRBG:                     return "\"CSIBayer10GRBG\"";
        case  percipio::RawPixelFormat::CSIBayer10RGGB:                     return "\"CSIBayer10RGGB\"";
        case  percipio::RawPixelFormat::CSIBayer10GBRG:                     return "\"CSIBayer10GBRG\"";
        case  percipio::RawPixelFormat::CSIBayer10BGGR:                     return "\"CSIBayer10BGGR\"";
        case  percipio::RawPixelFormat::CSIMono12:                          return "\"CSIMono12\"";
        case  percipio::RawPixelFormat::CSIBayer12GRBG:                     return "\"CSIBayer12GRBG\"";
        case  percipio::RawPixelFormat::CSIBayer12RGGB:                     return "\"CSIBayer12RGGB\"";
        case  percipio::RawPixelFormat::CSIBayer12GBRG:                     return "\"CSIBayer12GBRG\"";
        case  percipio::RawPixelFormat::CSIBayer12BGGR:                     return "\"CSIBayer12BGGR\"";
        case  percipio::RawPixelFormat::Depth16:                            return "\"Depth16\"";
        case  percipio::RawPixelFormat::YVYU:                               return "\"YVYU\"";
        case  percipio::RawPixelFormat::YUYV:                               return "\"YUYV\"";
        case  percipio::RawPixelFormat::Mono16:                             return "\"Mono16\"";
        case  percipio::RawPixelFormat::TOFIRMono16:                        return "\"TOFIRMono16\"";
        case  percipio::RawPixelFormat::RGB:                                return "\"RGB\"";
        case  percipio::RawPixelFormat::BGR:                                return "\"BGR\"";
        case  percipio::RawPixelFormat::JPEG:                               return "\"JPEG\"";
        case  percipio::RawPixelFormat::MJPG:                               return "\"MJPG\"";
        case  percipio::RawPixelFormat::RGB48:                              return "\"RGB48\"";
        case  percipio::RawPixelFormat::BGR48:                              return "\"BGR48\"";
        case  percipio::RawPixelFormat::XYZ48:                              return "\"XYZ48\"";
        case  percipio::RawPixelFormat::IMU:                                return "\"IMU\"";
        case  percipio::RawPixelFormat::Mono8:                              return "\"Mono8\"";
        case  percipio::RawPixelFormat::BayerGB8:                           return "\"BayerGB8\"";
        case  percipio::RawPixelFormat::BayerBG8:                           return "\"BayerBG8\"";
        case  percipio::RawPixelFormat::BayerGR8:                           return "\"BayerGR8\"";
        case  percipio::RawPixelFormat::BayerRG8:                           return "\"BayerRG8\"";
        case  percipio::RawPixelFormat::Mono10p:                            return "\"Mono10p\"";
        case  percipio::RawPixelFormat::CSIMono10P:                         return "\"CSIMono10P\"";
        case  percipio::RawPixelFormat::BayerGB10p:                         return "\"BayerGB10p\"";
        case  percipio::RawPixelFormat::CSIBayerGB10P:                      return "\"CSIBayerGB10P\"";
        case  percipio::RawPixelFormat::BayerBG10p:                         return "\"BayerBG10p\"";
        case  percipio::RawPixelFormat::CSIBayerBG10P:                      return "\"CSIBayerBG10P\"";
        case  percipio::RawPixelFormat::BayerGR10p:                         return "\"BayerGR10p\"";
        case  percipio::RawPixelFormat::CSIBayerGR10P:                      return "\"CSIBayerGR10P\"";
        case  percipio::RawPixelFormat::BayerRG10p:                         return "\"BayerRG10p\"";
        case  percipio::RawPixelFormat::CSIBayerRG10P:                      return "\"CSIBayerRG10P\"";
        case  percipio::RawPixelFormat::Mono12p:                            return "\"Mono12p\"";
        case  percipio::RawPixelFormat::CSIMono12P:                         return "\"CSIMono12P\"";
        case  percipio::RawPixelFormat::BayerGB12p:                         return "\"BayerGB12p\"";
        case  percipio::RawPixelFormat::CSIBayerGB12P:                      return "\"CSIBayerGB12P\"";
        case  percipio::RawPixelFormat::BayerBG12p:                         return "\"BayerBG12p\"";
        case  percipio::RawPixelFormat::CSIBayerBG12P:                      return "\"CSIBayerBG12P\"";
        case  percipio::RawPixelFormat::BayerGR12p:                         return "\"BayerGR12p\"";
        case  percipio::RawPixelFormat::CSIBayerGR12P:                      return "\"CSIBayerGR12P\"";
        case  percipio::RawPixelFormat::BayerRG12p:                         return "\"BayerRG12p\"";
        case  percipio::RawPixelFormat::CSIBayerRG12P:                      return "\"CSIBayerRG12P\"";
        case  percipio::RawPixelFormat::CSIMono14P:                         return "\"CSIMono14P\"";
        case  percipio::RawPixelFormat::CSIBayerGB14P:                      return "\"CSIBayerGB14P\"";
        case  percipio::RawPixelFormat::CSIBayerBG14P:                      return "\"CSIBayerBG14P\"";
        case  percipio::RawPixelFormat::CSIBayerGR14P:                      return "\"CSIBayerGR14P\"";
        case  percipio::RawPixelFormat::CSIBayerRG14P:                      return "\"CSIBayerRG14P\"";
        case  percipio::RawPixelFormat::BayerGB16:                          return "\"BayerGB16\"";
        case  percipio::RawPixelFormat::BayerBG16:                          return "\"BayerBG16\"";
        case  percipio::RawPixelFormat::BayerGR16:                          return "\"BayerGR16\"";
        case  percipio::RawPixelFormat::BayerRG16:                          return "\"BayerRG16\"";
        case  percipio::RawPixelFormat::RGB8:                               return "\"RGB8\"";
        case  percipio::RawPixelFormat::BGR8:                               return "\"BGR8\"";
        case  percipio::RawPixelFormat::YUV422_8:                           return "\"YUV422_8\"";
        case  percipio::RawPixelFormat::YUV422_8_UYVY:                      return "\"YUV422_8_UYVY\"";
        case  percipio::RawPixelFormat::YCbCr420_8_YY_CbCr_Planar:          return "\"YCbCr420_8_YY_CbCr_Planar\"";
        case  percipio::RawPixelFormat::YCbCr420_8_YY_CrCb_Planar:          return "\"YCbCr420_8_YY_CrCb_Planar\"";
        case  percipio::RawPixelFormat::YCbCr420_8_YY_CbCr_Semiplanar:      return "\"YCbCr420_8_YY_CbCr_Semiplanar\"";
        case  percipio::RawPixelFormat::YCbCr420_8_YY_CrCb_Semiplanar:      return "\"YCbCr420_8_YY_CrCb_Semiplanar\"";
        case  percipio::RawPixelFormat::Coord3D_C16:                        return "\"Coord3D_C16\"";
        case  percipio::RawPixelFormat::Coord3D_ABC16:                      return "\"Coord3D_ABC16\"";
        case  percipio::RawPixelFormat::Coord3D_ABC32f:                     return "\"Coord3D_ABC32f\"";
        case  percipio::RawPixelFormat::TofIR_FourGroup_Mono16:             return "\"TofIR_FourGroup_Mono16\"";
        default:                                                            return "\"Error: Undefined enum value\"";
    }
}

static const std::string PixelFormatToString(const percipio::PixelFormat e)
{
    switch(e) {
        case percipio::PixelFormat::UNDEFINED:      return "\"UNDEFINED\"";
		case percipio::PixelFormat::DEPTH16:        return "\"DEPTH16\"";
		case percipio::PixelFormat::DEPTH32F:       return "\"DEPTH32F\"";
		case percipio::PixelFormat::PointCloud:     return "\"PointCloud\"";
		case percipio::PixelFormat::GRAY8:          return "\"GRAY8\"";
		case percipio::PixelFormat::GRAY16:         return "\"GRAY16\"";
		case percipio::PixelFormat::GRAY32F:        return "\"GRAY32F\"";
		case percipio::PixelFormat::RGB24:          return "\"RGB24\"";
        default:                                    return "\"Error: Undefined enum value\"";
    }
}

static const std::string CameraEventCodeToString(const percipio::CameraEventCode e)
{
    switch(e) {
        case percipio::CameraEventCode::Closed:     return "\"Closed\"";
		case percipio::CameraEventCode::Opened:     return "\"Opened\"";
		case percipio::CameraEventCode::Started:    return "\"Started\"";
		case percipio::CameraEventCode::Stopped:    return "\"Stopped\"";
		case percipio::CameraEventCode::Offlined:   return "\"Offlined\"";
		case percipio::CameraEventCode::Error:      return "\"Error\"";
        default:                                    return "\"Error: Undefined enum value\"";
    }
}

static const std::string AccessModeToString(const percipio::AccessMode e)
{
    switch(e) {
        case percipio::AccessMode::NotAvailable:    return "\"NotAvailable\"";
        case percipio::AccessMode::Readable:        return "\"Readable\"";
        case percipio::AccessMode::Writable:        return "\"Writable\"";
        case percipio::AccessMode::ReadWritable:    return "\"ReadWritable\"";
        default:                                    return "\"Error: Undefined enum value\"";
    }
}

static const std::string FeatureTypeToString(const percipio::FeatureType e)
{
    switch(e) {
        case percipio::FeatureType::Undefined:      return "\"Undefined\"";
        case percipio::FeatureType::Bool:           return "\"Bool\"";
        case percipio::FeatureType::Int64:          return "\"Int64\"";
		case percipio::FeatureType::Float64:        return "\"Float64\"";
        case percipio::FeatureType::Enumeration:    return "\"Enumeration\"";
		case percipio::FeatureType::String:         return "\"String\"";
        case percipio::FeatureType::ByteArray:      return "\"ByteArray\"";
        case percipio::FeatureType::Dictionary:     return "\"Dictionary\"";
        default:                                    return "\"Error: Undefined enum value\"";
    }
}

static const std::string ValueTypeToString(const percipio::ValueType e)
{
    switch(e) {
        case percipio::ValueType::Undefined:        return "\"Undefined\"";
        case percipio::ValueType::Bool:             return "\"Bool\"";
        case percipio::ValueType::Int8:             return "\"Int8\"";
        case percipio::ValueType::UInt8:            return "\"UInt8\"";
        case percipio::ValueType::Int16:            return "\"Int16\"";
        case percipio::ValueType::UInt16:           return "\"UInt16\"";
        case percipio::ValueType::Int32:            return "\"Int32\"";
        case percipio::ValueType::UInt32:           return "\"UInt32\"";
        case percipio::ValueType::Int64:            return "\"Int64\"";
        case percipio::ValueType::UInt64:           return "\"UInt64\"";
        case percipio::ValueType::Float32:          return "\"Float32\"";
        case percipio::ValueType::Float64:          return "\"Float64\"";
        case percipio::ValueType::String:           return "\"String\"";
        case percipio::ValueType::Array:            return "\"Array\"";
        case percipio::ValueType::Dictionary:       return "\"Dictionary\"";
        default:                                    return "\"Error: Undefined enum value\"";
    }
}

static const std::string UsbInfoToString(const percipio::UsbInfo& c)
{
    std::ostringstream oss;
    oss << "{\"bus\":" << c.bus << 
       ",\"address\":" << c.address << "}";
    return oss.str();
}

static const std::string NetworkInfoToString(const percipio::NetworkInfo& c)
{
    std::ostringstream oss;
    oss << "{\"mac\":"       << "\"" << c.mac       << "\"" << 
           ",\"ip\":"        << "\"" << c.ip        << "\"" << 
           ",\"netmask\":"   << "\"" << c.netmask   << "\"" << 
           ",\"gateway\":"   << "\"" << c.gateway   << "\"" << 
           ",\"broadcast\":" << "\"" << c.broadcast << "\"" << "}";
    return oss.str();
}

static const std::string InterfaceInfoToString(const percipio::InterfaceInfo& c)
{
    std::ostringstream oss;
    oss << "{\"interface_type\":"   << InterfaceTypeToString(c.interface_type) << 
            ",\"name\":"            << "\"" << c.name << "\"" << 
            ",\"id\":"              << "\"" << c.id << "\"" << 
            ",\"network_info\":"    << NetworkInfoToString(c.network_info) << "}";
    return oss.str();
}

static const std::string CameraInfoToString(const percipio::CameraInfo& c)
{
    std::ostringstream oss;
    oss << "{\"interface_info\":"      << InterfaceInfoToString(c.interface_info) <<
            ",\"network_info\":"       << NetworkInfoToString(c.network_info) <<
            ",\"usb_info\":"           << UsbInfoToString(c.usb_info) <<
            ",\"serial_number\":"      << "\"" << c.serial_number << "\"" << 
            ",\"name\":"               << "\"" << c.name << "\"" << 
            ",\"model\":"              << "\"" << c.model << "\"" << 
            ",\"vendor\":"             << "\"" << c.vendor << "\"" << 
            ",\"firmware_version\":"   << "\"" << c.firmware_version << "\"" << 
            ",\"state\":"              << CameraStatusToString(c.state) << "}";
    return oss.str();
}

static const std::string UserSetToString(const percipio::UserSet& c)
{
    std::ostringstream oss;
    oss <<  "{\"sid\":"     << "\"" << c.sid << "\"" << 
            ",\"name\":"    << "\"" << c.name << "\"" << "}";
    return oss.str();
}

static const std::string CameraIntrinsicToString(const percipio::CameraIntrinsic& intr)
{
    std::ostringstream oss;
    oss << "{"    
        << "\"" << "data" << "\"" << ":["
        << "[" << intr.data[0] << "," << intr.data[1] << "," << intr.data[2] << "],"
        << "[" << intr.data[3] << "," << intr.data[4] << "," << intr.data[5] << "],"
        << "[" << intr.data[6] << "," << intr.data[7] << "," << intr.data[8] << "]"
        << "]"
    <<   "}";
    return oss.str();
}

static const std::string CameraExtrinsicToString(const percipio::CameraExtrinsic& extr)
{
    std::ostringstream oss;
    oss << "{"    
        << "\"" << "data" << "\"" << ":["
        << "[" << extr.data[0]  << "," << extr.data[1]  << "," << extr.data[2]  << "," << extr.data[3] << "],"
        << "[" << extr.data[4]  << "," << extr.data[5]  << "," << extr.data[6]  << "," << extr.data[7] << "],"
        << "[" << extr.data[8]  << "," << extr.data[9]  << "," << extr.data[10] << "," << extr.data[11] << "],"
        << "[" << extr.data[12] << "," << extr.data[13] << "," << extr.data[14] << "," << extr.data[15] << "]"
        << "]"
    <<   "}";
    return oss.str();
}

static const std::string CameraDistortionToString(const percipio::CameraDistortion& dist)
{
    std::ostringstream oss;
    oss << "[";
    size_t cnt = sizeof(dist.data) / sizeof(float);
    for(size_t i = 0; i < cnt;  i++) {
        oss << dist.data[i];
        if(i != (cnt - 1))
            oss << ",";
    }
    oss << "]";
    return oss.str();
}

static const std::string CameraRotationToString(const percipio::CameraRotation& rota)
{
    std::ostringstream oss;
    oss << "{"    
        << "\"" << "data" << "\"" << ":["
        << "[" << rota.data[0] << "," << rota.data[1] << "," << rota.data[2] << "],"
        << "[" << rota.data[3] << "," << rota.data[4] << "," << rota.data[5] << "],"
        << "[" << rota.data[6] << "," << rota.data[7] << "," << rota.data[8] << "]"
        << "]"
    <<   "}";
    return oss.str();
}

static const std::string CalibInfoToString(const percipio::CalibInfo& cali)
{
    std::ostringstream oss;
    oss << "{"
        << "\"" << "intrinsic" << "\":" << CameraIntrinsicToString(cali.intrinsic) << ","
        << "\"" << "extrinsic" << "\":" << CameraExtrinsicToString(cali.extrinsic) << ","
        << "\"" << "distortion" << "\":" << CameraDistortionToString(cali.distortion)
        << "}";
    return oss.str();
}

static const std::string ImageModeToString(const percipio::ImageMode& mode)
{
    std::ostringstream oss;
    oss << "{"
        << "\"" << "width"  << "\":" << mode.width << ","
        << "\"" << "height" << "\":" << mode.height << ","
        << "\"" << "pixel_format" << "\":" << RawPixelFormatToString(mode.pixel_format)

        << "}";
    return oss.str();
}

static const std::string ImageToString(percipio::Image& img)
{
    std::ostringstream oss;
    if(img.IsValid()) {
        oss << "{"
            << "\"" << "width"  << "\":" << img.width() << ","
            << "\"" << "height"  << "\":" << img.height() << ","
            << "\"" << "pixel format"  << "\":" << PixelFormatToString(img.pixel_format()) << ","
            << "\"" << "time_stamp"  << "\":" << img.time_stamp() << ","
            << "\"" << "frame_index"  << "\":" << img.frame_index() << ","
            << "\"" << "sensor"  << "\":" << "\"" << img.sensor() << "\"" << ","
            << "\"" << "calib_info"  << "\":" << CalibInfoToString(img.calib_info()) << ","
            << "\"" << "scale_unit"  << "\":" << img.scale_unit()
            << "}";
    } else {
        oss << "\"Invalid\"";
    }
    return oss.str();
}

static const std::string Int64RangeToString(const percipio::Int64Range c)
{
    std::ostringstream oss;
    oss << "{"
        << "\"" << "minValue"  << "\":"  << c.minValue << ","
        << "\"" << "maxValue"  << "\":"  << c.maxValue << ","
        << "\"" << "step"  << "\":" << c.step
        << "}";
    return oss.str();
}

static const std::string Float64RangeToString(const percipio::Float64Range c)
{
    std::ostringstream oss;
    oss << "{"
        << "\"" << "minValue"  << "\":"  << c.minValue << ","
        << "\"" << "maxValue"  << "\":"  << c.maxValue << ","
        << "\"" << "step"  << "\":" << c.step
        << "}";
    return oss.str();
}

void bind_cameraDefines(pybind11::module_ &m) {
    auto percipio = m.def_submodule("percipio", "percipio namespace");

    // Export SensorType 
    auto sensor_type = percipio.def_submodule("SensorType", "Sensor type constants");
    sensor_type.attr("DEPTH") = percipio::SensorType::Depth.c_str();
    sensor_type.attr("LEFT") = percipio::SensorType::Left.c_str();
    sensor_type.attr("RIGHT") = percipio::SensorType::Right.c_str();
    sensor_type.attr("COLOR") = percipio::SensorType::Color.c_str();

    // Export enum CameraState
    py::enum_<percipio::CameraState>(percipio, "CameraState")
        .value("NotFound",  percipio::CameraState::NotFound)
        .value("Occupied",  percipio::CameraState::Occupied)
        .value("Opened",    percipio::CameraState::Opened)
        .value("Closed",    percipio::CameraState::Closed)
        .value("Capturing", percipio::CameraState::Capturing)
        .value("Offlined",  percipio::CameraState::Offlined)
        .value("Error",     percipio::CameraState::Error)
        .export_values()
        .def("__str__", &CameraStatusToString)
        .def("__repr__", &CameraStatusToString);

    // Export enum InterfaceType
    py::enum_<percipio::InterfaceType>(percipio, "InterfaceType")
        .value("Unknown", percipio::InterfaceType::Unknown)
        .value("USB", percipio::InterfaceType::USB)
        .value("Network", percipio::InterfaceType::Network)
        .export_values()
        .def("__str__", &InterfaceTypeToString)
        .def("__repr__", &InterfaceTypeToString);

    // Export struct UsbInfo
    py::class_<percipio::UsbInfo>(percipio, "UsbInfo")
        .def(py::init<>())
        .def("copy", [](const percipio::UsbInfo& self) { return percipio::UsbInfo(self); })
        .def_readwrite("bus", &percipio::UsbInfo::bus)
        .def_readwrite("address", &percipio::UsbInfo::address)
        .def("__str__", &UsbInfoToString)
        .def("__repr__", &UsbInfoToString);

    // Export struct NetworkInfo
    py::class_<percipio::NetworkInfo>(percipio, "NetworkInfo")
        .def(py::init<>())
        .def("copy", [](const percipio::NetworkInfo& self) { return percipio::NetworkInfo(self); })
        .def_readwrite("mac", &percipio::NetworkInfo::mac)
        .def_readwrite("ip", &percipio::NetworkInfo::ip)
        .def_readwrite("netmask", &percipio::NetworkInfo::netmask)
        .def_readwrite("gateway", &percipio::NetworkInfo::gateway)
        .def_readwrite("broadcast", &percipio::NetworkInfo::broadcast)
        .def("__str__", &NetworkInfoToString)
        .def("__repr__", &NetworkInfoToString);

    // Export struct InterfaceInfo
    py::class_<percipio::InterfaceInfo>(percipio, "InterfaceInfo")
        .def(py::init<>())
        .def("copy", [](const percipio::InterfaceInfo& self) { return percipio::InterfaceInfo(self); })
        .def_readwrite("interface_type", &percipio::InterfaceInfo::interface_type)
        .def_readwrite("name", &percipio::InterfaceInfo::name)
        .def_readwrite("id", &percipio::InterfaceInfo::id)
        .def_readwrite("network_info", &percipio::InterfaceInfo::network_info)
        .def("__str__", &InterfaceInfoToString)
        .def("__repr__", &InterfaceInfoToString);

    // Export struct CameraInfo
    py::class_<percipio::CameraInfo>(percipio, "CameraInfo")
        .def(py::init<>())
        .def("copy", [](const percipio::CameraInfo& self) { return percipio::CameraInfo(self); })
        .def_readwrite("interface_info", &percipio::CameraInfo::interface_info)
        .def_readwrite("network_info", &percipio::CameraInfo::network_info)
        .def_readwrite("usb_info", &percipio::CameraInfo::usb_info)
        //.def_readwrite("interface_id", &percipio::CameraInfo::interface_id)
        //.def_readwrite("interface_ip", &percipio::CameraInfo::interface_ip)
        //.def_readwrite("interface_name", &percipio::CameraInfo::interface_name)
        .def_readwrite("serial_number", &percipio::CameraInfo::serial_number)
        .def_readwrite("name", &percipio::CameraInfo::name)
        .def_readwrite("model", &percipio::CameraInfo::model)
        .def_readwrite("vendor", &percipio::CameraInfo::vendor)
        .def_readwrite("firmware_version", &percipio::CameraInfo::firmware_version)
        .def_readwrite("state", &percipio::CameraInfo::state)
        .def("__str__", &CameraInfoToString)
        .def("__repr__", &CameraInfoToString);

    // Export struct UserSet
    py::class_<percipio::UserSet>(percipio, "UserSet")
        .def(py::init<>())
        .def("copy", [](const percipio::UserSet& self) { return percipio::UserSet(self); })
        .def_readwrite("sid", &percipio::UserSet::sid)
        .def_readwrite("name", &percipio::UserSet::name)
        .def("__str__", &UserSetToString)
        .def("__repr__", &UserSetToString);

    // Export struct CameraIntrinsic (R+W)
    py::class_<percipio::CameraIntrinsic>(percipio, "CameraIntrinsic")
        .def(py::init<>())
        .def("copy", [](const percipio::CameraIntrinsic& self) { return percipio::CameraIntrinsic(self); })
        .def_property("matrix",
            [](percipio::CameraIntrinsic& self) -> py::array_t<float> {
                return py::array_t<float>(
                    {3, 3},
                    {sizeof(float)*3, sizeof(float)},
                    self.data,
                    py::cast(self)
                );
            },
            [](percipio::CameraIntrinsic& self, py::array_t<float> arr) {
                // size check
                if (arr.size() != 9) {
                    throw std::runtime_error("Input array must have exactly 9 elements");
                }
                
                auto r = arr.mutable_unchecked<2>();
                if (r.shape(0) != 3 || r.shape(1) != 3) {
                    throw std::runtime_error("Input must be a 3x3 matrix");
                }
                
                for (int i = 0; i < 3; ++i) {
                    for (int j = 0; j < 3; ++j) {
                        self.data[i * 3 + j] = r(i, j);
                    }
                }
            })
        .def("__getitem__", [](percipio::CameraIntrinsic& self, std::pair<int, int> idx) {
            if (idx.first < 0 || idx.first >= 3 || idx.second < 0 || idx.second >= 3) {
                throw py::index_error("Index out of range");
            }
            return self.data[idx.first * 3 + idx.second];
        })
        .def("__setitem__", [](percipio::CameraIntrinsic& self, std::pair<int, int> idx, float value) {
            if (idx.first < 0 || idx.first >= 3 || idx.second < 0 || idx.second >= 3) {
                throw py::index_error("Index out of range");
            }
            self.data[idx.first * 3 + idx.second] = value;
        })
        .def("__str__", &CameraIntrinsicToString)
        .def("__repr__", &CameraIntrinsicToString);

    // Export struct CameraExtrinsic (R+W)
    py::class_<percipio::CameraExtrinsic>(percipio, "CameraExtrinsic")
        .def(py::init<>())
        .def("copy", [](const percipio::CameraExtrinsic& self) { return percipio::CameraExtrinsic(self); })
        .def_property("matrix",
            [](percipio::CameraExtrinsic& self) -> py::array_t<float> {
                return py::array_t<float>(
                    {4, 4},
                    {sizeof(float)*4, sizeof(float)},
                    self.data,
                    py::cast(self)
                );
            },
            [](percipio::CameraExtrinsic& self, py::array_t<float> arr) {
                if (arr.size() != 16) {
                    throw std::runtime_error("Input array must have exactly 16 elements");
                }
                auto r = arr.mutable_unchecked<2>();
                if (r.shape(0) != 4 || r.shape(1) != 4) {
                    throw std::runtime_error("Input must be a 4x4 matrix");
                }
                for (int i = 0; i < 4; ++i) {
                    for (int j = 0; j < 4; ++j) {
                        self.data[i * 4 + j] = r(i, j);
                    }
                }
            })
        .def("__getitem__", [](percipio::CameraExtrinsic& self, std::pair<int, int> idx) {
            if (idx.first < 0 || idx.first >= 4 || idx.second < 0 || idx.second >= 4) {
                throw py::index_error("Index out of range");
            }
            return self.data[idx.first * 4 + idx.second];
        })
        .def("__setitem__", [](percipio::CameraExtrinsic& self, std::pair<int, int> idx, float value) {
            if (idx.first < 0 || idx.first >= 4 || idx.second < 0 || idx.second >= 4) {
                throw py::index_error("Index out of range");
            }
            self.data[idx.first * 4 + idx.second] = value;
        })
        .def("__str__", &CameraExtrinsicToString)
        .def("__repr__", &CameraExtrinsicToString);

    // Export struct CameraDistortion (R+W)
    py::class_<percipio::CameraDistortion>(percipio, "CameraDistortion")
        .def(py::init<>())
        .def("copy", [](const percipio::CameraDistortion& self) { return percipio::CameraDistortion(self); })
        .def_property("coefficients",
            [](percipio::CameraDistortion& self) -> py::array_t<float> {
                return py::array_t<float>(
                    {12},
                    {sizeof(float)},
                    self.data,
                    py::cast(self)
                );
            },
            [](percipio::CameraDistortion& self, py::array_t<float> arr) {
                if (arr.size() != 12) {
                    throw std::runtime_error("Input array must have exactly 12 elements");
                }
                auto r = arr.mutable_unchecked<1>();
                for (int i = 0; i < 12; ++i) {
                    self.data[i] = r(i);
                }
            })
        .def("__getitem__", [](percipio::CameraDistortion& self, int idx) {
            if (idx < 0 || idx >= 12) {
                throw py::index_error("Index out of range");
            }
            return self.data[idx];
        })
        .def("__setitem__", [](percipio::CameraDistortion& self, int idx, float value) {
            if (idx < 0 || idx >= 12) {
                throw py::index_error("Index out of range");
            }
            self.data[idx] = value;
        })
        .def("__str__", &CameraDistortionToString)
        .def("__repr__", &CameraDistortionToString);

    // Export struct CameraRotation (R+W)
    py::class_<percipio::CameraRotation>(percipio, "CameraRotation")
        .def(py::init<>())
        .def("copy", [](const percipio::CameraRotation& self) { return percipio::CameraRotation(self); })
        .def_property("matrix",
            [](percipio::CameraRotation& self) -> py::array_t<float> {
                return py::array_t<float>(
                    {3, 3},
                    {sizeof(float)*3, sizeof(float)},
                    self.data,
                    py::cast(self)
                );
            },
            [](percipio::CameraRotation& self, py::array_t<float> arr) {
                if (arr.size() != 9) {
                    throw std::runtime_error("Input array must have exactly 9 elements");
                }
                auto r = arr.mutable_unchecked<2>();
                if (r.shape(0) != 3 || r.shape(1) != 3) {
                    throw std::runtime_error("Input must be a 3x3 matrix");
                }
                for (int i = 0; i < 3; ++i) {
                    for (int j = 0; j < 3; ++j) {
                        self.data[i * 3 + j] = r(i, j);
                    }
                }
            })
        .def("__getitem__", [](percipio::CameraRotation& self, std::pair<int, int> idx) {
            if (idx.first < 0 || idx.first >= 3 || idx.second < 0 || idx.second >= 3) {
                throw py::index_error("Index out of range");
            }
            return self.data[idx.first * 3 + idx.second];
        })
        .def("__setitem__", [](percipio::CameraRotation& self, std::pair<int, int> idx, float value) {
            if (idx.first < 0 || idx.first >= 3 || idx.second < 0 || idx.second >= 3) {
                throw py::index_error("Index out of range");
            }
            self.data[idx.first * 3 + idx.second] = value;
        })
        .def("__str__", &CameraRotationToString)
        .def("__repr__", &CameraRotationToString);

    // Export struct CalibInfo
    py::class_<percipio::CalibInfo>(percipio, "CalibInfo")
        .def(py::init<>())
        .def("copy", [](const percipio::CalibInfo& self) { return percipio::CalibInfo(self); })
        .def_readwrite("intrinsic", &percipio::CalibInfo::intrinsic)
        .def_readwrite("extrinsic", &percipio::CalibInfo::extrinsic)
        .def_readwrite("distortion", &percipio::CalibInfo::distortion)
        .def("__str__", &CalibInfoToString)
        .def("__repr__", &CalibInfoToString);

    // Export enum RawPixelFormat
    py::enum_<percipio::RawPixelFormat>(percipio, "RawPixelFormat")
        .value("Undefined", percipio::RawPixelFormat::Undefined)
        .value("Mono", percipio::RawPixelFormat::Mono)
        .value("Bayer8GB", percipio::RawPixelFormat::Bayer8GB)
        .value("Bayer8BG", percipio::RawPixelFormat::Bayer8BG)
        .value("Bayer8GR", percipio::RawPixelFormat::Bayer8GR)
        .value("Bayer8RG", percipio::RawPixelFormat::Bayer8RG)
        .value("Bayer8GRBG", percipio::RawPixelFormat::Bayer8GRBG)
        .value("Bayer8RGGB", percipio::RawPixelFormat::Bayer8RGGB)
        .value("Bayer8GBRG", percipio::RawPixelFormat::Bayer8GBRG)
        .value("Bayer8BGGR", percipio::RawPixelFormat::Bayer8BGGR)
        .value("CSIMono10", percipio::RawPixelFormat::CSIMono10)
        .value("CSIBayer10GRBG", percipio::RawPixelFormat::CSIBayer10GRBG)
        .value("CSIBayer10RGGB", percipio::RawPixelFormat::CSIBayer10RGGB)
        .value("CSIBayer10GBRG", percipio::RawPixelFormat::CSIBayer10GBRG)
        .value("CSIBayer10BGGR", percipio::RawPixelFormat::CSIBayer10BGGR)
        .value("CSIMono12", percipio::RawPixelFormat::CSIMono12)
        .value("CSIBayer12GRBG", percipio::RawPixelFormat::CSIBayer12GRBG)
        .value("CSIBayer12RGGB", percipio::RawPixelFormat::CSIBayer12RGGB)
        .value("CSIBayer12GBRG", percipio::RawPixelFormat::CSIBayer12GBRG)
        .value("CSIBayer12BGGR", percipio::RawPixelFormat::CSIBayer12BGGR)
        .value("Depth16", percipio::RawPixelFormat::Depth16)
        .value("YVYU", percipio::RawPixelFormat::YVYU)
        .value("YUYV", percipio::RawPixelFormat::YUYV)
        .value("Mono16", percipio::RawPixelFormat::Mono16)
        .value("TOFIRMono16", percipio::RawPixelFormat::TOFIRMono16)
        .value("RGB", percipio::RawPixelFormat::RGB)
        .value("BGR", percipio::RawPixelFormat::BGR)
        .value("JPEG", percipio::RawPixelFormat::JPEG)
        .value("MJPG", percipio::RawPixelFormat::MJPG)
        .value("RGB48", percipio::RawPixelFormat::RGB48)
        .value("BGR48", percipio::RawPixelFormat::BGR48)
        .value("XYZ48", percipio::RawPixelFormat::XYZ48)
        .value("IMU", percipio::RawPixelFormat::IMU)
        .value("Mono8", percipio::RawPixelFormat::Mono8)
        .value("BayerGB8", percipio::RawPixelFormat::BayerGB8)
        .value("BayerBG8", percipio::RawPixelFormat::BayerBG8)
        .value("BayerGR8", percipio::RawPixelFormat::BayerGR8)
        .value("BayerRG8", percipio::RawPixelFormat::BayerRG8)
        .value("Mono10p", percipio::RawPixelFormat::Mono10p)
        .value("CSIMono10P", percipio::RawPixelFormat::CSIMono10P)
        .value("BayerGB10p", percipio::RawPixelFormat::BayerGB10p)
        .value("CSIBayerGB10P", percipio::RawPixelFormat::CSIBayerGB10P)
        .value("BayerBG10p", percipio::RawPixelFormat::BayerBG10p)
        .value("CSIBayerBG10P", percipio::RawPixelFormat::CSIBayerBG10P)
        .value("BayerGR10p", percipio::RawPixelFormat::BayerGR10p)
        .value("CSIBayerGR10P", percipio::RawPixelFormat::CSIBayerGR10P)
        .value("BayerRG10p", percipio::RawPixelFormat::BayerRG10p)
        .value("CSIBayerRG10P", percipio::RawPixelFormat::CSIBayerRG10P)
        .value("Mono12p", percipio::RawPixelFormat::Mono12p)
        .value("CSIMono12P", percipio::RawPixelFormat::CSIMono12P)
        .value("BayerGB12p", percipio::RawPixelFormat::BayerGB12p)
        .value("CSIBayerGB12P", percipio::RawPixelFormat::CSIBayerGB12P)
        .value("BayerBG12p", percipio::RawPixelFormat::BayerBG12p)
        .value("CSIBayerBG12P", percipio::RawPixelFormat::CSIBayerBG12P)
        .value("BayerGR12p", percipio::RawPixelFormat::BayerGR12p)
        .value("CSIBayerGR12P", percipio::RawPixelFormat::CSIBayerGR12P)
        .value("BayerRG12p", percipio::RawPixelFormat::BayerRG12p)
        .value("CSIBayerRG12P", percipio::RawPixelFormat::CSIBayerRG12P)
        .value("CSIMono14P", percipio::RawPixelFormat::CSIMono14P)
        .value("CSIBayerGB14P", percipio::RawPixelFormat::CSIBayerGB14P)
        .value("CSIBayerBG14P", percipio::RawPixelFormat::CSIBayerBG14P)
        .value("CSIBayerGR14P", percipio::RawPixelFormat::CSIBayerGR14P)
        .value("CSIBayerRG14P", percipio::RawPixelFormat::CSIBayerRG14P)
        .value("BayerGB16", percipio::RawPixelFormat::BayerGB16)
        .value("BayerBG16", percipio::RawPixelFormat::BayerBG16)
        .value("BayerGR16", percipio::RawPixelFormat::BayerGR16)
        .value("BayerRG16", percipio::RawPixelFormat::BayerRG16)
        .value("RGB8", percipio::RawPixelFormat::RGB8)
        .value("BGR8", percipio::RawPixelFormat::BGR8)
        .value("YUV422_8", percipio::RawPixelFormat::YUV422_8)
        .value("YUV422_8_UYVY", percipio::RawPixelFormat::YUV422_8_UYVY)
        .value("YCbCr420_8_YY_CbCr_Planar", percipio::RawPixelFormat::YCbCr420_8_YY_CbCr_Planar)
        .value("YCbCr420_8_YY_CrCb_Planar", percipio::RawPixelFormat::YCbCr420_8_YY_CrCb_Planar)
        .value("YCbCr420_8_YY_CbCr_Semiplanar", percipio::RawPixelFormat::YCbCr420_8_YY_CbCr_Semiplanar)
        .value("YCbCr420_8_YY_CrCb_Semiplanar", percipio::RawPixelFormat::YCbCr420_8_YY_CrCb_Semiplanar)
        .value("Coord3D_C16", percipio::RawPixelFormat::Coord3D_C16)
        .value("Coord3D_ABC16", percipio::RawPixelFormat::Coord3D_ABC16)
        .value("Coord3D_ABC32f", percipio::RawPixelFormat::Coord3D_ABC32f)
        .value("TofIR_FourGroup_Mono16", percipio::RawPixelFormat::TofIR_FourGroup_Mono16)
        .export_values()
        .def("__str__", &RawPixelFormatToString)
        .def("__repr__", &RawPixelFormatToString);

    // Export enum PixelFormat
    py::enum_<percipio::PixelFormat>(percipio, "PixelFormat")
        .value("UNDEFINED", percipio::PixelFormat::UNDEFINED)
        .value("DEPTH16", percipio::PixelFormat::DEPTH16)
        .value("DEPTH32F", percipio::PixelFormat::DEPTH32F)
        .value("PointCloud", percipio::PixelFormat::PointCloud)
        .value("GRAY8", percipio::PixelFormat::GRAY8)
        .value("GRAY16", percipio::PixelFormat::GRAY16)
        .value("GRAY32F", percipio::PixelFormat::GRAY32F)
        .value("RGB24", percipio::PixelFormat::RGB24)
        .export_values()
        .def("__str__", &PixelFormatToString)
        .def("__repr__", &PixelFormatToString);

    // Export struct ImageMode
    py::class_<percipio::ImageMode>(percipio, "ImageMode")
        .def(py::init<>())
        .def("copy", [](const percipio::ImageMode& self) { return percipio::ImageMode(self); })
        .def_readwrite("width", &percipio::ImageMode::width)
        .def_readwrite("height", &percipio::ImageMode::height)
        .def_readwrite("pixel_format", &percipio::ImageMode::pixel_format)
        .def("__str__", &ImageModeToString)
        .def("__repr__", &ImageModeToString);

    // Bind class Image
    py::class_<percipio::Image>(percipio, "Image")
        .def(py::init<>())
        .def("IsValid", &percipio::Image::IsValid)
        .def("width", &percipio::Image::width)
        .def("height", &percipio::Image::height)
        .def("pixel_format", &percipio::Image::pixel_format)
        .def("data", &percipio::Image::data)
        .def("time_stamp", &percipio::Image::time_stamp)
        .def("frame_index", &percipio::Image::frame_index)
        .def("sensor", &percipio::Image::sensor)
        .def("calib_info", &percipio::Image::calib_info)
        .def("scale_unit", &percipio::Image::scale_unit)
        // add NumPy interface_id
        .def("to_numpy", [](percipio::Image& img) -> py::object {
            auto fmt = img.pixel_format();
            const auto data_ptr = img.data();
            auto height = img.height();
            auto width = img.width();
            switch (fmt) {
                case percipio::PixelFormat::GRAY8:
                    return py::array_t<uint8_t>(
                        {height, width},
                        {width * sizeof(uint8_t), sizeof(uint8_t)},
                        data_ptr
                    );
                case percipio::PixelFormat::GRAY16:
                    return py::array_t<uint16_t>(
                        {height, width},
                        {width * sizeof(uint16_t), sizeof(uint16_t)},
                        reinterpret_cast<const uint16_t*>(data_ptr)
                    );
                case percipio::PixelFormat::RGB24:
                    return py::array_t<uint8_t>(
                        {height, width, 3},
                        {width * 3, 3, 1},
                        data_ptr
                    );
                case percipio::PixelFormat::DEPTH16:
                    return py::array_t<uint16_t>(
                        {height, width},
                        {width * sizeof(uint16_t), sizeof(uint16_t)},
                        reinterpret_cast<const uint16_t*>(data_ptr)
                    );
                case percipio::PixelFormat::DEPTH32F:
                case percipio::PixelFormat::GRAY32F:
                    return py::array_t<float>(
                        {height, width},
                        {width * sizeof(float), sizeof(float)},
                        reinterpret_cast<const float*>(data_ptr)
                    );
                case percipio::PixelFormat::PointCloud:
                    return py::array_t<float>(
                        {height, width, 3},
                        {width * sizeof(float) * 3, sizeof(float)},
                        reinterpret_cast<const float*>(data_ptr)
                    );
                default:
                    throw std::runtime_error("Unsupported pixel format");
            }
        }, py::return_value_policy::copy)
        .def("__str__", &ImageToString)
        .def("__repr__", &ImageToString);

    // Export class FrameSet
    //py::class_<percipio::FrameSet>(percipio, "FrameSet")
    //    .def("GetImage", &percipio::FrameSet::GetImage, py::arg("sensor_type"));
    py::class_<percipio::FrameSet>(percipio, "FrameSet")
        .def("GetImage", [](percipio::FrameSet& frame, const std::string& sensor_name) -> percipio::Image {
            return frame.GetImage(sensor_name);
        }, py::return_value_policy::copy);


    // Export enum CameraEventCode
    py::enum_<percipio::CameraEventCode>(percipio, "CameraEventCode")
        .value("Closed", percipio::CameraEventCode::Closed)
        .value("Opened", percipio::CameraEventCode::Opened)
        .value("Started", percipio::CameraEventCode::Started)
        .value("Stopped", percipio::CameraEventCode::Stopped)
        .value("Offlined", percipio::CameraEventCode::Offlined)
        .value("Error", percipio::CameraEventCode::Error)
        .export_values()
        .def("__str__", &CameraEventCodeToString)
        .def("__repr__", &CameraEventCodeToString);

    m.def("CameraEventCodeToString", &percipio::CameraEventCodeToString, py::arg("CameraEventCode"));

    // Export enum AccessMode
    py::enum_<percipio::AccessMode>(percipio, "AccessMode")
        .value("NotAvailable", percipio::AccessMode::NotAvailable)
        .value("Readable", percipio::AccessMode::Readable)
        .value("Writable", percipio::AccessMode::Writable)
        .value("ReadWritable", percipio::AccessMode::ReadWritable)
        .export_values()
        .def("__str__", &AccessModeToString)
        .def("__repr__", &AccessModeToString);

    //Export enum FeatureType
    py::enum_<percipio::FeatureType>(percipio, "FeatureType")
        .value("Undefined",     percipio::FeatureType::Undefined)
        .value("Bool",          percipio::FeatureType::Bool)
        .value("Int64",         percipio::FeatureType::Int64)
        .value("Float64",       percipio::FeatureType::Float64)
        .value("Enumeration",   percipio::FeatureType::Enumeration)
        .value("String",        percipio::FeatureType::String)
        .value("ByteArray",     percipio::FeatureType::ByteArray)
        .value("Dictionary",    percipio::FeatureType::Dictionary)
        .export_values()
        .def("__str__", &FeatureTypeToString)
        .def("__repr__", &FeatureTypeToString);

    //Export enum ValueType
    py::enum_<percipio::ValueType>(percipio, "ValueType")
        .value("Undefined",     percipio::ValueType::Undefined)
        .value("Bool",          percipio::ValueType::Bool)
        .value("Int8",          percipio::ValueType::Int8)
        .value("UInt8",         percipio::ValueType::UInt8)
        .value("Int16",         percipio::ValueType::Int16)
        .value("UInt16",        percipio::ValueType::UInt16)
        .value("Int32",         percipio::ValueType::Int32)
        .value("UInt32",        percipio::ValueType::UInt32)
        .value("Int64",         percipio::ValueType::Int64)
        .value("UInt64",        percipio::ValueType::UInt64)
        .value("Float32",       percipio::ValueType::Float32)
        .value("Float64",       percipio::ValueType::Float64)
        .value("String",        percipio::ValueType::String)
        .value("Array",         percipio::ValueType::Array)
        .value("Dictionary",    percipio::ValueType::Dictionary)
        .export_values()
        .def("__str__", &ValueTypeToString)
        .def("__repr__", &ValueTypeToString);

    // Export struct Int64Range
    py::class_<percipio::Int64Range>(percipio, "Int64Range")
        .def(py::init<>())
        .def("copy", [](const percipio::Int64Range& self) { return percipio::Int64Range(self); })
        .def_readwrite("minValue", &percipio::Int64Range::minValue)
        .def_readwrite("maxValue", &percipio::Int64Range::maxValue)
        .def_readwrite("step", &percipio::Int64Range::step)
        .def("__str__", &Int64RangeToString)
        .def("__repr__", &Int64RangeToString);

    // Export struct Float64Range
    py::class_<percipio::Float64Range>(percipio, "Float64Range")
        .def(py::init<>())
        .def("copy", [](const percipio::Float64Range& self) { return percipio::Float64Range(self); })
        .def_readwrite("minValue", &percipio::Float64Range::minValue)
        .def_readwrite("maxValue", &percipio::Float64Range::maxValue)
        .def_readwrite("step", &percipio::Float64Range::step)
        .def("__str__", &Float64RangeToString)
        .def("__repr__", &Float64RangeToString);
    
}
