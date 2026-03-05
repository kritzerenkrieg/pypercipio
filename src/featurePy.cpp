#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "sdk/feature.h"

namespace py = pybind11;

static const std::string EnumItemToString(const percipio::EnumItem c)
{
    std::ostringstream oss;
    oss << "{"
        << "\"" << "value"  << "\":"  << c.value << ","
        << "\"" << "name"  << "\":"  << c.name
        << "}";
    return oss.str();
}

void bind_feature(pybind11::module_ &m) {
    auto percipio = m.def_submodule("percipio", "Percipio namespace");

    py::class_<percipio::EnumItem>(percipio, "EnumItem")
        .def(py::init<>())
        .def("copy", [](const percipio::EnumItem& self) { return percipio::EnumItem(self); })
        .def_readwrite("name", &percipio::EnumItem::name)
        .def_readwrite("value", &percipio::EnumItem::value)
        .def("__str__", &EnumItemToString)
        .def("__repr__", &EnumItemToString);

    // Bind Feature
    py::class_<percipio::Feature, std::shared_ptr<percipio::Feature>>(percipio, "Feature")
        .def(py::init<>())
        .def("copy", [](const percipio::Feature& self) { return percipio::Feature(self); })
    .def("IsValid", &percipio::Feature::IsValid)
    .def("GetName", &percipio::Feature::GetName)  // 返回std::string自动转Python str
    .def("GetType", &percipio::Feature::GetType)  // 假设FeatureType已绑定
    .def("GetAccessMode", 
         [](percipio::Feature& self) {
            percipio::AccessMode mode;
            percipio::CameraApiStatus status = self.GetAccessMode(mode);
            return py::make_tuple(mode, status);  // 返回元组(status, mode)
         })
    .def("GetValue", 
         [](percipio::Feature& self) {
            percipio::Value val;
            percipio::CameraApiStatus status = self.GetValue(val);
            return py::make_tuple(val, status);  // 返回元组(status, value)
         })
    .def("SetValue", 
         [](percipio::Feature& self, const percipio::Value& val) {
            return self.SetValue(val);  // 直接返回状态码
         })

    .def("GetIntRange", 
         [](percipio::Feature& self) {
            percipio::Int64Range range;
            percipio::CameraApiStatus status = self.GetRange(range);
            return py::make_tuple(range, status);
         })
    .def("GetFloatRange", 
         [](percipio::Feature& self) {
            percipio::Float64Range range;
            percipio::CameraApiStatus status = self.GetRange(range);
            return py::make_tuple(range, status);
         })
    .def("GetEnumItems", 
         [](percipio::Feature& self) {
            std::vector<percipio::EnumItem> items;
            percipio::CameraApiStatus status = self.GetEnumItems(items);
            return py::make_tuple(items, status);
         });
}