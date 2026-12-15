cmake_minimum_required(VERSION 3.20)
project(FakeFPS LANGUAGES CXX)

if(NOT WIN32 OR NOT MSVC)
    message(FATAL_ERROR "FakeFPS must be built with MSVC for 32-bit Windows.")
endif()

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "Select the Win32 (x86) generator platform.")
endif()

if(NOT DEFINED SF_SDK_ROOT OR NOT EXISTS "${SF_SDK_ROOT}/SFAPI/SAMPFUNCS.lib")
    message(FATAL_ERROR "SF_SDK_ROOT must point to the SAMPFUNCS SDK SFPlugin folder.")
endif()

add_library(FakeFPS SHARED src/FakeFPS.cpp)
target_include_directories(FakeFPS PRIVATE "${SF_SDK_ROOT}/SFAPI")
target_link_directories(FakeFPS PRIVATE "${SF_SDK_ROOT}/SFAPI")
target_link_libraries(FakeFPS PRIVATE SAMPFUNCS kernel32)

target_compile_features(FakeFPS PRIVATE cxx_std_14)
target_compile_definitions(FakeFPS PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX SAMPFUNCS_API=__declspec(dllimport))
set_property(TARGET FakeFPS PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
set_target_properties(FakeFPS PROPERTIES
    PREFIX ""
    SUFFIX ".asi"
    OUTPUT_NAME "FakeFPS"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/out"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/out"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/out"
    LIBRARY_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/out"
)
