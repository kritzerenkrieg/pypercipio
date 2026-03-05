#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include <pybind11/operators.h>
#include <cstdint>
#include <limits>
#include <type_traits>
#include "sdk/value.h"
#include "iostream"

namespace py = pybind11;

template <typename T>
T safe_convert(const percipio::Value& v, percipio::ValueType expected_type, const char* type_name) {
    if (v.GetType() != expected_type) {
        throw std::runtime_error("Value is not " + std::string(type_name));
    }
    return static_cast<T>(v);
}

template <typename T>
T safe_value_cast(py::int_ value, const char* type_name) {
    try {
        return value.cast<T>();
    } catch (const py::cast_error&) {
        throw std::out_of_range(
            std::string("Value too large for ") + type_name
        );
    }
}

template <typename T>
T safe_int_cast(py::int_ value, const char* type_name) {
    // 获取类型范围信息
    constexpr T min_value = std::numeric_limits<T>::min();
    constexpr T max_value = std::numeric_limits<T>::max();
    constexpr bool is_signed = std::numeric_limits<T>::is_signed;
    
    // 尝试转换为 int64_t 进行范围检查
    int64_t v;
    try {
        v = value.cast<int64_t>();
    } catch (const py::cast_error&) {
        // 处理超大整数
        try {
            uint64_t uv = value.cast<uint64_t>();
            if (is_signed || uv > static_cast<uint64_t>(max_value)) {
                throw std::out_of_range(
                    "Value " + std::to_string(uv) + 
                    " is too large for " + type_name
                );
            }
            return static_cast<T>(uv);
        } catch (const py::cast_error&) {
            throw std::invalid_argument("Invalid integer value");
        }
    }
    
    // 检查范围
    if (v < static_cast<int64_t>(min_value)) {
        throw std::out_of_range(
            "Value " + std::to_string(v) + 
            " is too small for " + type_name
        );
    }
    
    if (v > static_cast<int64_t>(max_value)) {
        throw std::out_of_range(
            "Value " + std::to_string(v) + 
            " is too large for " + type_name
        );
    }
    
    return static_cast<T>(v);
}

// 安全浮点数转换模板
template <typename T>
T safe_float_cast(py::float_ value, const char* type_name) {
    double v = value.cast<double>();
    
    // 检查范围
    if (v < -std::numeric_limits<T>::max()) {
        throw std::out_of_range(
            "Value " + std::to_string(v) + " is too small for " + type_name
        );
    }
    
    if (v > std::numeric_limits<T>::max()) {
        throw std::out_of_range(
            "Value " + std::to_string(v) + " is too large for " + type_name
        );
    }
    
    return static_cast<T>(v);
}

// 专用转换函数
bool to_boolean(py::int_ value) {
    return safe_int_cast<bool>(value, "boolean"); 
}

int8_t to_int8(py::int_ value) { 
    return safe_int_cast<int8_t>(value, "int8_t"); 
}

uint8_t to_uint8(py::int_ value) { 
    return safe_int_cast<uint8_t>(value, "uint8_t"); 
}

int16_t to_int16(py::int_ value) { 
    return safe_int_cast<int16_t>(value, "int16_t"); 
}

uint16_t to_uint16(py::int_ value) { 
    return safe_int_cast<uint16_t>(value, "uint16_t"); 
}

int32_t to_int32(py::int_ value) { 
    return safe_int_cast<int32_t>(value, "int32_t"); 
}

uint32_t to_uint32(py::int_ value) { 
    return safe_int_cast<uint32_t>(value, "uint32_t"); 
}

int64_t to_int64(py::int_ value) { 
    return value.cast<int64_t>(); 
}

uint64_t to_uint64(py::int_ value) { 
    return value.cast<uint64_t>(); 
}

float to_float(py::float_ value) {
    return safe_float_cast<float>(value, "float32"); 
}

double to_double(py::float_ value) { 
    return value.cast<double>(); 
}

static std::string ValueToString(percipio::Value& v)
{
    switch (v.GetType()) {
    case percipio::ValueType::Bool:    return v.operator bool() ? std::string("true") : std::string("false");
    case percipio::ValueType::Int8:    return std::to_string(v.operator int8_t());
    case percipio::ValueType::UInt8:   return std::to_string(v.operator uint8_t());
    case percipio::ValueType::Int16:   return std::to_string(v.operator int16_t());
    case percipio::ValueType::UInt16:  return std::to_string(v.operator uint16_t());
    case percipio::ValueType::Int32:   return std::to_string(v.operator int32_t());
    case percipio::ValueType::UInt32:  return std::to_string(v.operator uint32_t());
    case percipio::ValueType::Int64:   return std::to_string(v.operator int64_t());
    case percipio::ValueType::UInt64:  return std::to_string(v.operator uint64_t());
    case percipio::ValueType::Float32: return std::to_string(v.operator float());
    case percipio::ValueType::Float64: return std::to_string(v.operator double());
    case percipio::ValueType::String:  return v.operator std::string();
    default:                           return std::string("<Value type=") + std::to_string(static_cast<int>(v.GetType())) + ">";
    }
}

void bind_value(pybind11::module_ &m) {
    auto percipio = m.def_submodule("percipio", "Percipio namespace");

    percipio.attr("BOOL")      = "bool";
    percipio.attr("INT8")      = "int8";
    percipio.attr("UINT8")     = "uint8";
    percipio.attr("INT16")     = "int16";
    percipio.attr("UINT16")    = "uint16";
    percipio.attr("INT32")     = "int32";
    percipio.attr("UINT32")    = "uint32";
    percipio.attr("INT64")     = "int64";
    percipio.attr("UINT64")    = "uint64";
    percipio.attr("FLOAT32")   = "float32";
    percipio.attr("FLOAT64")   = "float64";

    // Bind Value
    py::class_<percipio::Value>(percipio, "Value")
        .def(py::init([](py::int_ value, py::object type_hint) {
            if (type_hint.is(py::none())) {
                throw std::invalid_argument("Unspecified value type");
            }
            
            std::string type_str = py::str(type_hint);
            if (type_str == "bool")     return percipio::Value(to_boolean(value));
            if (type_str == "int8")     return percipio::Value(to_int8(value));
            if (type_str == "uint8")    return percipio::Value(to_uint8(value));
            if (type_str == "int16")    return percipio::Value(to_int16(value));
            if (type_str == "uint16")   return percipio::Value(to_uint16(value));
            if (type_str == "int32")    return percipio::Value(to_int32(value));
            if (type_str == "uint32")   return percipio::Value(to_uint32(value));
            if (type_str == "int64")    return percipio::Value(to_int64(value));
            if (type_str == "uint64")   return percipio::Value(to_uint64(value));
            if (type_str == "float32")   return percipio::Value(static_cast<float>(to_uint64(value)));
            if (type_str == "float64")   return percipio::Value(static_cast<double>(to_uint64(value)));
            throw std::invalid_argument("Unsupported value type: " + type_str);
        }), py::arg("value"), py::arg("type"))

        .def(py::init([](py::float_ value, const std::string& type) {
            if (type == "bool")    return percipio::Value(static_cast<bool>    ( to_float(value)  ));
            if (type == "int8")    return percipio::Value(static_cast<int8_t>  ( to_float(value)  ));
            if (type == "uint8")   return percipio::Value(static_cast<uint8_t> ( to_float(value)  ));
            if (type == "int16")   return percipio::Value(static_cast<int16_t> ( to_float(value)  ));
            if (type == "uint16")  return percipio::Value(static_cast<uint8_t> ( to_float(value)  ));
            if (type == "int32")   return percipio::Value(static_cast<int32_t> ( to_float(value)  ));
            if (type == "uint32")  return percipio::Value(static_cast<uint32_t>( to_float(value)  ));
            if (type == "int64")   return percipio::Value(static_cast<int64_t> ( to_double(value) ));
            if (type == "uint64")  return percipio::Value(static_cast<uint64_t>( to_double(value) ));
            if (type == "float32") return percipio::Value(to_float(value));
            if (type == "float64") return percipio::Value(to_double(value));
            throw std::invalid_argument("Unsupported value type: " + type);
        }), py::arg("value"), py::arg("type"))

        .def(py::init<const std::string&>())
        .def("copy", [](const percipio::Value& self) { return percipio::Value(self); })

        // 类型检查方法
        .def("GetType",      &percipio::Value::GetType, "Get value type")
        .def("IsUndefined",  &percipio::Value::IsUndefined, "Check if undefined")
        .def("IsBool",       &percipio::Value::IsBool, "Check if boolean")
        .def("IsInt8",       &percipio::Value::IsInt8, "Check if int8")
        .def("IsUInt8",      &percipio::Value::IsUInt8, "Check if uint8")
        .def("IsInt16",      &percipio::Value::IsInt16, "Check if int16")
        .def("IsUInt16",     &percipio::Value::IsUInt16, "Check if uint16")
        .def("IsInt32",      &percipio::Value::IsInt32, "Check if int32")
        .def("IsUInt32",     &percipio::Value::IsUInt32, "Check if uint32")
        .def("IsInt64",      &percipio::Value::IsInt64, "Check if int64")
        .def("IsUInt64",     &percipio::Value::IsUInt64, "Check if uint64")
        .def("IsFloat",      &percipio::Value::IsFloat, "Check if float")
        .def("IsDouble",     &percipio::Value::IsDouble, "Check if double")
        .def("IsString",     &percipio::Value::IsString, "Check if string")
        .def("IsArray",      &percipio::Value::IsArray, "Check if array")
        .def("IsDictionary", &percipio::Value::IsDictionary, "Check if dictionary")
        
        // 安全转换方法 (Pythonic接口)
        .def("as_bool", [](const percipio::Value& v) {
            return safe_convert<bool>(v, percipio::ValueType::Bool, "bool");
        }, "Convert to bool (with type check)")
        
        .def("as_number", [](const percipio::Value& v) {
            // 根据实际大小自动选择最合适的整数类型
            if (v.IsInt8()) return py::int_(v.operator int8_t());
            if (v.IsUInt8()) return py::int_(v.operator uint8_t());
            if (v.IsInt16()) return py::int_(v.operator int16_t());
            if (v.IsUInt16()) return py::int_(v.operator uint16_t());
            if (v.IsInt32()) return py::int_(v.operator int32_t());
            if (v.IsUInt32()) return py::int_(v.operator uint32_t());
            if (v.IsInt64()) return py::int_(v.operator int64_t());
            if (v.IsUInt64()) return py::int_(v.operator uint64_t());
            throw std::runtime_error("Value is not an integer type");
        }, "Convert to Python int (auto-detect size)")
        
        .def("as_float", [](const percipio::Value& v) {
            // 自动处理float/double
            if (v.IsFloat()) return py::float_(v.operator float());
            if (v.IsDouble()) return py::float_(v.operator double());
            throw std::runtime_error("Value is not a float or double");
        }, "Convert to Python float")
        
        .def("as_string", [](const percipio::Value& v) {
            return safe_convert<std::string>(v, percipio::ValueType::String, "string");
        }, "Convert to string")
       
        .def("__bool__", [](const percipio::Value& v) {
            if (!v.IsBool()) {
                throw std::runtime_error("Value is not a boolean");
            }
            return v.operator bool();
        })

        .def("__int__", [](const percipio::Value& v) {
            switch (v.GetType()) {
                case percipio::ValueType::Int8:     return static_cast<int64_t>(static_cast<int8_t>(v));
                case percipio::ValueType::UInt8:    return static_cast<int64_t>(static_cast<uint8_t>(v));
                case percipio::ValueType::Int16:    return static_cast<int64_t>(static_cast<int16_t>(v));
                case percipio::ValueType::UInt16:   return static_cast<int64_t>(static_cast<uint16_t>(v));
                case percipio::ValueType::Int32:    return static_cast<int64_t>(static_cast<int32_t>(v));
                case percipio::ValueType::UInt32:   return static_cast<int64_t>(static_cast<uint32_t>(v));
                case percipio::ValueType::Int64:    return static_cast<int64_t>(static_cast<int64_t>(v));
                case percipio::ValueType::UInt64:   return static_cast<int64_t>(static_cast<uint64_t>(v));
                default:                            throw std::runtime_error("Value is not a integer");
            }
        })

        .def("__uint__", [](const percipio::Value& v) {
            switch (v.GetType()) {
                case percipio::ValueType::Int8:     return static_cast<uint64_t>(static_cast<int8_t>(v));
                case percipio::ValueType::UInt8:    return static_cast<uint64_t>(static_cast<uint8_t>(v));
                case percipio::ValueType::Int16:    return static_cast<uint64_t>(static_cast<int16_t>(v));
                case percipio::ValueType::UInt16:   return static_cast<uint64_t>(static_cast<uint16_t>(v));
                case percipio::ValueType::Int32:    return static_cast<uint64_t>(static_cast<int32_t>(v));
                case percipio::ValueType::UInt32:   return static_cast<uint64_t>(static_cast<uint32_t>(v));
                case percipio::ValueType::Int64:    return static_cast<uint64_t>(static_cast<int64_t>(v));
                case percipio::ValueType::UInt64:   return static_cast<uint64_t>(static_cast<uint64_t>(v));
                default:                            throw std::runtime_error("Value is not a integer");
            }
        })

        .def("__float__", [](const percipio::Value& v) {
            switch (v.GetType()) {
                case percipio::ValueType::Float32:  return static_cast<double>(static_cast<float>(v));
                case percipio::ValueType::Float64:  return static_cast<double>(v);
                default:                            throw py::type_error("Value cannot be converted to float");
            }
        })

        .def("__str__",  &ValueToString)
        .def("__repr__", &ValueToString)
        
        // 容器类型访问
#if 0
        .def("GetArray", [](const percipio::Value& v) {
            if (!v.IsArray()) {
                throw std::runtime_error("Value is not an array");
            }
            return v.GetArray();
        }, "Get as array (list of Value objects)")
        
        .def("GetDictionary", [](const percipio::Value& self) -> py::dict {
            if (!self.IsDictionary()) {
                throw py::type_error("Value is not a dictionary");
            }
            
            //py::scoped_interpreter guard{};
            //return self.GetDictionary();
            auto dic = self.GetDictionary();
            py::dict result;
            for (auto& pair : dic) {
                py::str str = pair.first;
                result[str] = pair.second;
            }
            return result;
        }, R"pbdoc(
            Get the dictionary representation of the value.
            
            Returns:
                dict: A Python dictionary with string keys and Value values.
                
            Raises:
                TypeError: If the value is not a dictionary.
        )pbdoc")

        // 访问字典项
        .def("__getitem__", [](const percipio::Value& self, const std::string& key) -> percipio::Value {
            if (!self.IsDictionary()) {
                throw py::type_error("Value is not a dictionary");
            }
            
            auto dict = self.GetDictionary();
            for (auto& pair : dict) {
                if (pair.first == key) {
                    return pair.second;
                }
            }
            throw py::key_error("Key '" + key + "' not found");
        })

        // 检查键是否存在
        .def("__contains__", [](const percipio::Value& self, const std::string& key) -> bool {
            if (!self.IsDictionary()) {
                return false;
            }
            
            auto dict = self.GetDictionary();
            for (auto& pair : dict) {
                if (pair.first == key) {
                    return true;
                }
            }
            return false;
        })

        // 获取所有键
        .def("keys", [](const percipio::Value& self) -> py::list {
            if (!self.IsDictionary()) {
                throw py::type_error("Value is not a dictionary");
            }
            
            auto dict = self.GetDictionary();
            py::list keys;
            for (auto& pair : dict) {
                keys.append(pair.first); // 安全：使用 std::string
            }
            return keys;
        })

        // 获取所有值
        .def("values", [](const percipio::Value& self) -> py::list {
            if (!self.IsDictionary()) {
                throw py::type_error("Value is not a dictionary");
            }
            
            auto dict = self.GetDictionary();
            py::list values;
            for (auto& pair : dict) {
                values.append(pair.second);
            }
            return values;
        })

        // 获取所有键值对
        .def("items", [](const percipio::Value& self) -> py::list {
            if (!self.IsDictionary()) {
                throw py::type_error("Value is not a dictionary");
            }
            
            auto dict = self.GetDictionary();
            py::list items;
            for (auto& pair : dict) {
                items.append(py::make_tuple(pair.first, pair.second)); // 安全
            }
            return items;
        })
#endif
        ;
}