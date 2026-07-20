cmake_minimum_required(VERSION 3.18)
project(yolo_deploy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

SET(CMAKE_CXX_FLAGS_DEBUG "$ENV{CXXFLAGS} -fopenmp -O0 -Wall -Wextra -Wno-unknown-pragmas -Wno-unused-function -g -ggdb")
SET(CMAKE_CXX_FLAGS_RELEASE "$ENV{CXXFLAGS} -fopenmp -O3 -Wall -Wextra -Wno-unknown-pragmas -Wno-unused-function -DNDEBUG")
SET(CMAKE_CXX_FLAGS_MinSizeRel "$ENV{CXXFLAGS} -fopenmp -Os -Wextra -Wno-unknown-pragmas -Wno-unused-function -DNDEBUG")
SET(CMAKE_CXX_FLAGS_RelWithDebInfo "$ENV{CXXFLAGS} -fopenmp -O2 -Wextra -Wno-unknown-pragmas -Wno-unused-function -g -ggdb -DNDEBUG")

SET(CMAKE_C_FLAGS_DEBUG "$ENV{CFLAGS} -fopenmp -O0 -Wall -Wextra -Wno-unknown-pragmas -Wno-unused-function -g -ggdb")
SET(CMAKE_C_FLAGS_RELEASE "$ENV{CFLAGS} -fopenmp -O3 -Wall -Wextra -Wno-unknown-pragmas -Wno-unused-function -DNDEBUG")
SET(CMAKE_C_FLAGS_MinSizeRel "$ENV{CFLAGS} -fopenmp -Os -Wextra -Wno-unknown-pragmas -Wno-unused-function -DNDEBUG")
SET(CMAKE_C_FLAGS_RelWithDebInfo "$ENV{CFLAGS} -fopenmp -O2 -Wextra -Wno-unknown-pragmas -Wno-unused-function -g -ggdb -DNDEBUG")

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    message(STATUS "Setting build type to Debug as none was specified.")
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Choose the type of build." FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release" "MinSizeRel" "RelWithDebInfo")
endif()
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# Use separate output dirs per config so Debug/Release can coexist
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${CMAKE_BUILD_TYPE}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${CMAKE_BUILD_TYPE}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${CMAKE_BUILD_TYPE}/lib")

# Debug/Release compiler flags
set(CMAKE_CXX_FLAGS_DEBUG   "-g -O0 -Wall -Wextra")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

# OnnxRuntime third-party package (manual setup, prebuilt config expects lib64/)
set(ONNXRUNTIME_ROOT "${CMAKE_SOURCE_DIR}/third_party/onnxruntime")
set(ONNXRUNTIME_INCLUDE_DIR "${ONNXRUNTIME_ROOT}/include")
set(ONNXRUNTIME_LIB_DIR    "${ONNXRUNTIME_ROOT}/lib")

include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/third_party/onnxruntime/include)

find_package(OpenCV REQUIRED)

add_library(onnxruntime SHARED IMPORTED)
set_target_properties(onnxruntime PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${ONNXRUNTIME_INCLUDE_DIR}"
    IMPORTED_LOCATION "${ONNXRUNTIME_LIB_DIR}/libonnxruntime.so.1.23.2"
    IMPORTED_SONAME "libonnxruntime.so.1"
)

add_executable(yolo_demo app/main.cpp src/Preprocessor.cpp src/YoloDetector.cpp)
target_link_libraries(yolo_demo PRIVATE onnxruntime ${OpenCV_LIBS})

# Pass default model path as compile-time macro
target_compile_definitions(yolo_demo PRIVATE
    DEFAULT_MODEL_PATH="${CMAKE_SOURCE_DIR}/models/yolov8n.onnx"
)

# Make sure the runtime can find libonnxruntime.so at runtime
set_target_properties(yolo_demo PROPERTIES
    BUILD_RPATH "${ONNXRUNTIME_LIB_DIR}"
    INSTALL_RPATH "${ONNXRUNTIME_LIB_DIR}"
)
