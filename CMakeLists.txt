cmake_minimum_required(VERSION 3.14)
project(TyCameraPy LANGUAGES CXX)

# 查找 Python
set(REQUESTED_PYTHON_VERSION "" CACHE STRING "Specify Python version (e.g., 3.9, 3.10). Leave empty for any available version.")
set(PYTHON_COMPONENTS Interpreter Development)

# 动态构建 find_package 参数
if(REQUESTED_PYTHON_VERSION STREQUAL "")
    # 自动检测任何Python版本
    set(FIND_PYTHON_ARGS "")
    message(STATUS "Detecting default Python version...")
else()
    # 查找指定版本
    set(FIND_PYTHON_ARGS ${REQUESTED_PYTHON_VERSION} "EXACT")
    message(STATUS "Looking for Python ${REQUESTED_PYTHON_VERSION}")
endif()

find_package(Python ${FIND_PYTHON_ARGS} REQUIRED COMPONENTS ${PYTHON_COMPONENTS})
set(REQUESTED_PYTHON_VERSION "${Python_VERSION}" CACHE STRING "Python version to use (leave empty for auto-detect)" FORCE)
message(STATUS "Using Python version: ${Python_VERSION}")
message(STATUS "Python module install path: ${Python_SITEARCH}")

# 添加 pybind11
add_subdirectory(pybind11)

# 源文件定义
set(MODULE_SOURCES
    src/main.cpp
    src/versionPy.cpp
    src/cameraApiStatusPy.cpp
    src/cameraDefinesPy.cpp
    src/CameraUtilsPy.cpp
    src/userSetManagerPy.cpp
    src/cameraPy.cpp
    src/featurePy.cpp
    src/valuePy.cpp
    src/depthProcPy.cpp
)

#add_definitions(-DPYTHON_API_DEBUG)

# 创建模块
pybind11_add_module(TyCameraPy ${MODULE_SOURCES})

# 设置目标属性
set_target_properties(TyCameraPy PROPERTIES
    CXX_STANDARD 11
    CXX_STANDARD_REQUIRED ON
    OUTPUT_NAME "TyCameraPy"
    PREFIX ""
)

if (MSVC)
    set(CPP_SDK_PATH "$ENV{PERCIPIO_SDK}/API/cpp") 
    target_link_directories(TyCameraPy PRIVATE
        $<$<CONFIG:Debug>:${CPP_SDK_PATH}/Debug/lib>
        $<$<CONFIG:Release>:${CPP_SDK_PATH}/Release/lib>)
else()
    set(CPP_SDK_PATH "/opt/Percipio_SDK/API/cpp") 
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        target_link_directories(TyCameraPy PRIVATE ${CPP_SDK_PATH}/Debug/lib)
    elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
        target_link_directories(TyCameraPy PRIVATE ${CPP_SDK_PATH}/Release/lib)
    endif()
endif()
target_include_directories(TyCameraPy PRIVATE ${CPP_SDK_PATH}/include)


# 平台特定后缀
if(WIN32)
    set_target_properties(TyCameraPy PROPERTIES SUFFIX ".pyd")
else()
    set_target_properties(TyCameraPy PROPERTIES SUFFIX ".so")
endif()

# 包含目录
target_include_directories(TyCameraPy PRIVATE
    ${Python_INCLUDE_DIRS}
    ${pybind11_INCLUDE_DIRS}
)

if(PROJECT_IS_TOP_LEVEL)
    target_link_libraries(TyCameraPy PRIVATE
        ucvcameraapi
    )
else()
    target_link_libraries(TyCameraPy PRIVATE ucvcameraapi)
endif()

install(TARGETS TyCameraPy
    DESTINATION bin/TyLibrary
    COMPONENT runtime
)

# 安装环境脚本
install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/env/ty_env.py"
    DESTINATION bin
    COMPONENT runtime
)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/python/
    DESTINATION bin
    COMPONENT runtime)

# 构建后部署 - 用于开发测试
if(WIN32)
    set(DEPLOY_DIR "$<TARGET_FILE_DIR:TyCameraPy>/TyLibrary")
    set(ENV_DIR "$<TARGET_FILE_DIR:TyCameraPy>")
    
    file(GLOB UCV_LIB_FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/ucv/bin/*.dll"
        "${CMAKE_CURRENT_SOURCE_DIR}/ucv/bin/*.exe"
    )

    add_custom_command(TARGET TyCameraPy POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "${DEPLOY_DIR}"
        COMMAND ${CMAKE_COMMAND} -E copy
            "$<TARGET_FILE:TyCameraPy>"
            "${DEPLOY_DIR}/"
        COMMENT "Creating deployment directory and copying module"
    )
else()
    set(DEPLOY_DIR "${CMAKE_CURRENT_BINARY_DIR}/TyLibrary")
    set(ENV_DIR ${CMAKE_CURRENT_BINARY_DIR})

    file(GLOB UCV_LIB_FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/ucv/lib/*.so*"
    )
    
    add_custom_command(TARGET TyCameraPy POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "${DEPLOY_DIR}"
        COMMAND ${CMAKE_COMMAND} -E copy
            "$<TARGET_FILE:TyCameraPy>"
            "${DEPLOY_DIR}/"
        COMMENT "Creating deployment directory and copying module"
    )
endif()

# 复制 UCV 共享库
foreach(file IN LISTS UCV_LIB_FILES)
    add_custom_command(TARGET TyCameraPy POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${file}"
            "${DEPLOY_DIR}/"
        COMMENT "Copying ${file} to deployment"
    )
endforeach()

# 复制环境脚本
add_custom_command(TARGET TyCameraPy POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        "${CMAKE_CURRENT_SOURCE_DIR}/env/ty_env.py"
        "${ENV_DIR}/"
    COMMENT "Copying environment script"
)