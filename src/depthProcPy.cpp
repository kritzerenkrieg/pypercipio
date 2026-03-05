#include <pybind11/stl.h>
#include <pybind11/pybind11.h>
#include <pybind11/functional.h>
#include <pybind11/complex.h>

#include "sdk/depthProc.h"

namespace py = pybind11;

void bind_depthProc(pybind11::module_ &m) {
    auto percipio = m.def_submodule("percipio", "Percipio namespace");

    //绑定 PointXYZ 结构体
    py::class_<percipio::PointXYZ>(m, "PointXYZ")
        .def(py::init<>())
        .def_readwrite("x", &percipio::PointXYZ::x)
        .def_readwrite("y", &percipio::PointXYZ::y)
        .def_readwrite("z", &percipio::PointXYZ::z)
        .def("__repr__", [](const percipio::PointXYZ& p) {
            return "PointXYZ(x:" + std::to_string(p.x) + 
                   ", y:" + std::to_string(p.y) + 
                   ", z:" + std::to_string(p.z) + ")";
        });

    //绑定 PointCloud 类
    py::class_<percipio::PointCloud>(m, "PointCloud")
        .def(py::init<>())
        .def(py::init<const percipio::PointCloud&>())
        .def("GetPoints", &percipio::PointCloud::GetPoints, "Get all points in the point cloud")
        .def("hasPositions", &percipio::PointCloud::hasPositions, "Check if point cloud has positions")
        .def("getPointCount", &percipio::PointCloud::getPointCount, "Get the number of points in the point cloud")
        .def("__repr__", [](const percipio::PointCloud& pc) {
            return "PointCloud(points=" + std::to_string(pc.getPointCount()) + ")";
        });

    //绑定 DepthProc 类的静态方法
    py::class_<percipio::DepthProc>(percipio, "DepthProc")
        .def_static("UndistortImage", [](const percipio::Image& srcImage) {
            percipio::CameraApiStatusCode status = percipio::CameraApiStatusCode::Success;
            percipio::Image result = percipio::DepthProc::UndistortImage(
                srcImage, nullptr, &status);
            return std::make_tuple(result, status);
        }, py::arg("srcImage"), 
           "Undistort an image")

        .def_static("UndistortImage", [](const percipio::Image& srcImage,
                                         percipio::CameraIntrinsic& newIntrinsic) {
            percipio::CameraApiStatusCode status = percipio::CameraApiStatusCode::Success;
            percipio::CameraIntrinsic* newIntrinsicPtr = (percipio::CameraIntrinsic*)&newIntrinsic;
            percipio::Image result = percipio::DepthProc::UndistortImage(
                srcImage, newIntrinsicPtr, &status);
            return std::make_tuple(result, status);
        }, py::arg("srcImage"), py::arg("newIntrinsic"),
           "Undistort an image")
/*
        .def_static("UndistortImage2", [](const percipio::Image& srcImage,
                                         const percipio::CameraIntrinsic& intrinsic, 
                                         const percipio::CameraDistortion& distortion,
                                         const percipio::CameraRotation& rotation,
                                         const percipio::CameraIntrinsic& newIntrinsic) {
            percipio::CameraApiStatusCode status = percipio::CameraApiStatusCode::Success;
            percipio::Image result = percipio::DepthProc::UndistortImage2(
                srcImage, intrinsic, distortion, rotation, newIntrinsic, &status);
            
            return std::make_tuple(result, status);
        }, py::arg("srcImage"), py::arg("intrinsic"), py::arg("distortion"), py::arg("rotation"), py::arg("newIntrinsic"),
           "Undistort an image")
*/
        .def_static("SpeckleFilter", [](const percipio::Image& imageIn, 
                                        double difference,
                                        double maxSpeckleSize) {
            percipio::CameraApiStatusCode status = percipio::CameraApiStatusCode::Success;
            percipio::Image result = percipio::DepthProc::SpeckleFilter(
                imageIn, difference, maxSpeckleSize, &status);
            return std::make_tuple(result, status);
        }, py::arg("imageIn"), py::arg("difference"), py::arg("maxSpeckleSize"),
           "Apply speckle filter to depth image")

        .def_static("DepthEnhenceFilter", [](const std::vector<percipio::Image>& depthImages,
                                             float sigma_s, float sigma_r,
                                             int outlier_win_sz, float outlier_rate) {
            percipio::CameraApiStatusCode status = percipio::CameraApiStatusCode::Success;
            
            percipio::Image result = percipio::DepthProc::DepthEnhenceFilter(
                depthImages, sigma_s, sigma_r, outlier_win_sz, outlier_rate, nullptr, &status);
            
            return std::make_tuple(result, status);
        }, py::arg("depthImages"), py::arg("sigma_s"), py::arg("sigma_r"),
           py::arg("outlier_win_sz"), py::arg("outlier_rate"),
           "Apply depth enhancement filter")
        
        .def_static("DepthEnhenceFilter", [](const std::vector<percipio::Image>& depthImages,
                                             float sigma_s, float sigma_r,
                                             int outlier_win_sz, float outlier_rate,
                                             const percipio::Image& guideImage) {
            percipio::CameraApiStatusCode status = percipio::CameraApiStatusCode::Success;
            percipio::Image* guidePtr = (percipio::Image*)&guideImage;
            
            percipio::Image result = percipio::DepthProc::DepthEnhenceFilter(
                depthImages, sigma_s, sigma_r, outlier_win_sz, outlier_rate, guidePtr, &status);
            
            return std::make_tuple(result, status);
        }, py::arg("depthImages"), py::arg("sigma_s"), py::arg("sigma_r"),
           py::arg("outlier_win_sz"), py::arg("outlier_rate"), py::arg("guideImage"),
           "Apply depth enhancement filter")
        
        .def_static("DepthImageToPoint3d", [](const percipio::Image& depth) {
            percipio::CameraApiStatusCode status = percipio::CameraApiStatusCode::Success;
            percipio::PointCloud result = percipio::DepthProc::DepthImageToPoint3d(
                depth, &status);
            return std::make_tuple(result, status);
        }, py::arg("depth"), 
           "Convert depth image to 3D point cloud")
        
        .def_static("Point3dToDepthImage", [](const percipio::PointCloud& cloud,
                                              const percipio::CameraIntrinsic& depthIntrinsic,
                                              uint32_t depthW, uint32_t depthH,
                                              float f_target_scale) {
            percipio::CameraApiStatusCode status = percipio::CameraApiStatusCode::Success;
            percipio::Image result = percipio::DepthProc::Point3dToDepthImage(
                cloud, depthIntrinsic, depthW, depthH, f_target_scale, &status);
            return std::make_tuple(result, status);
        }, py::arg("cloud"), py::arg("depthIntrinsic"), py::arg("depthW"), py::arg("depthH"),
           py::arg("f_target_scale") = 1.0f,
           "Convert 3D point cloud to depth image")
        
        .def_static("Point3dToPoint3d", [](const percipio::PointCloud& point3dFrom,
                                           const percipio::CameraExtrinsic& extrinsic,
                                           bool inverse) {
            percipio::CameraApiStatusCode status = percipio::CameraApiStatusCode::Success;
            percipio::PointCloud result = percipio::DepthProc::Point3dToPoint3d(
                point3dFrom, extrinsic, &status, inverse);
            return std::make_tuple(result, status);
        }, py::arg("point3dFrom"), py::arg("extrinsic"), py::arg("inverse") = false,
           "Transform point cloud using extrinsic parameters")
        
        .def_static("MapRGBImageToDepthCoordinate", [](const percipio::Image& rgbIn,
                                                       const percipio::Image& depth) {
            percipio::CameraApiStatusCode status = percipio::CameraApiStatusCode::Success;
            percipio::Image result = percipio::DepthProc::MapRGBImageToDepthCoordinate(
                rgbIn, depth, &status);
            return std::make_tuple(result, status);
        }, py::arg("rgbIn"), py::arg("depth"),
           "Map RGB image to depth coordinate system")
        
        .def_static("MapGrayImageToDepthCoordinate", [](const percipio::Image& grayIn,
                                                        const percipio::Image& depth) {
            percipio::CameraApiStatusCode status = percipio::CameraApiStatusCode::Success;
            percipio::Image result = percipio::DepthProc::MapGrayImageToDepthCoordinate(
                grayIn, depth, &status);
            return std::make_tuple(result, status);
        }, py::arg("grayIn"), py::arg("depth"), 
           "Map grayscale image to depth coordinate system")
        
        .def_static("MapDepthImageToColorCoordinate", [](const percipio::Image& depthIn,
                                                         const percipio::Image& rgb) {
            percipio::CameraApiStatusCode status = percipio::CameraApiStatusCode::Success;
            percipio::Image result = percipio::DepthProc::MapDepthImageToColorCoordinate(
                depthIn, rgb, &status);
            return std::make_tuple(result, status);
        }, py::arg("depthIn"), py::arg("rgb"),
           "Map depth image to color coordinate system")
        
        .def_static("DepthInpaint", [](const percipio::Image& inputDepth,
                                       int kernelSize,
                                       int maxInternalHoleToBeFilled) {
            percipio::CameraApiStatusCode status = percipio::CameraApiStatusCode::Success;
            percipio::Image result = percipio::DepthProc::DepthInpaint(
                inputDepth, kernelSize, maxInternalHoleToBeFilled, &status);
            return std::make_tuple(result, status);
        }, py::arg("inputDepth"), 
           py::arg("kernelSize"), 
           py::arg("maxInternalHoleToBeFilled"), 
           "Depth image inpainting")
        
        .def_static("SpeckleFilterWithPhysicalSize", [](const percipio::Image& imgIn,
                                                        double difference,
                                                        double maxSpeckleSize,
                                                        double fx, double fy,
                                                        double cx, double cy,
                                                        double maxPhysicalSize,
                                                        double depthOffset) {
            percipio::CameraApiStatusCode status = percipio::CameraApiStatusCode::Success;
            percipio::Image result = percipio::DepthProc::SpeckleFilterWithPhysicalSize(
                imgIn, difference, maxSpeckleSize, fx, fy, cx, cy, 
                maxPhysicalSize, depthOffset, &status);
            return std::make_tuple(result, status);
        }, py::arg("imgIn"), py::arg("difference"), py::arg("maxSpeckleSize"),
           py::arg("fx"), py::arg("fy"), py::arg("cx"), py::arg("cy"),
           py::arg("maxPhysicalSize"),
           py::arg("depthOffset") = 0.0,
           "Speckle filter with physical size consideration");
}