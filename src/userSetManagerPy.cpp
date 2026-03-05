#include <pybind11/stl.h> 
#include "sdk/userSetManager.h"

namespace py = pybind11;

void bind_userSetManager(pybind11::module_ &m) {
    auto percipio = m.def_submodule("percipio", "Percipio namespace");

    // Bind UserSetManager
    py::class_<percipio::UserSetManager, std::shared_ptr<percipio::UserSetManager>>(percipio, "UserSetManager")
        // Bind the assignment operator to Python's assign method
        //.def("assign", [](percipio::UserSetManager& self, const percipio::UserSetManager& other) {
        //    self = other;//operator=
        //    return self;
        //}, py::return_value_policy::copy)

        //.def("copy", [](const percipio::UserSetManager& self) { return percipio::UserSetManager(self); })

        .def("GetAllUserSets", [](percipio::UserSetManager& self) {
            std::vector<percipio::UserSet> user_sets;
            percipio::CameraApiStatus status = self.GetAllUserSets(user_sets);
            return std::make_tuple(user_sets, status);
        }, "Retrieve all user sets")

         // Bind both overloads of SaveToUserSet
        .def("SaveToUserSet",
             static_cast<percipio::CameraApiStatus (percipio::UserSetManager::*)(const percipio::UserSet&)>(
                 &percipio::UserSetManager::SaveToUserSet),
             py::arg("user_set"), "Save to user set object")
        .def("SaveToUserSet",
             static_cast<percipio::CameraApiStatus (percipio::UserSetManager::*)(const std::string&)>(
                 &percipio::UserSetManager::SaveToUserSet),
             py::arg("user_set_name"), "Save to user set by name")

        .def("SaveToUserSetWithNewName", &percipio::UserSetManager::SaveToUserSetWithNewName, py::arg("old_name"),
             py::arg("new_name"), "Save current settings to user set with new name")

        .def("CurrentUserSet", [](percipio::UserSetManager& self) {
            std::string name;
            percipio::CameraApiStatus status = self.CurrentUserSet(name);
            return std::make_tuple(name, status);
        }, "Get the name of the currently used user set")

        .def("LoadUserSet", &percipio::UserSetManager::LoadUserSet, 
             py::arg("name"), "Load the specified user set")

        .def("GetPowerOnUserSet", [](percipio::UserSetManager& self) {
            std::string name;
            percipio::CameraApiStatus status = self.GetPowerOnUserSet(name);
            return std::make_tuple(name, status);
        }, "Retrieve the name of the user set that loads automatically at system boot")

        .def("SetPowerOnUserSet", &percipio::UserSetManager::SetPowerOnUserSet, 
             py::arg("name"), "Set the user set to load automatically at system boot");
}