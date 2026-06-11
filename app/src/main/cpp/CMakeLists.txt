# Set the minimum CMake version
cmake_minimum_required(VERSION 3.22.1)

# Set the project name
project("cppdemoapp")

# Android toolchain setup (replace with your Android NDK path)
set(ANDROID_NDK ${ANDROID_NDK} CACHE PATH "Path to Android NDK")
set(CMAKE_TOOLCHAIN_FILE $ENV{ANDROID_NDK}/build/cmake/android.toolchain.cmake)

# Specify the ABI and platform for Android
set(ANDROID_ABI "arm64-v8a")
set(ANDROID_PLATFORM android-21)

# Add the native C++ library
add_library(${CMAKE_PROJECT_NAME} SHARED
        native-lib.cpp)

# Set the path to Homebrew-installed curl and jsoncpp libraries (for macOS development only)
set(CURL_ROOT "/opt/homebrew/opt/curl")
set(JSONCPP_ROOT "/opt/homebrew/opt/jsoncpp")

# Manually set CURL_INCLUDE_DIR and CURL_LIBRARY paths for macOS (if using for local development)
set(CURL_INCLUDE_DIR "${CURL_ROOT}/include")
set(CURL_LIBRARY "${CURL_ROOT}/lib/libcurl.dylib")

# Manually set JsonCpp paths for macOS
set(JSONCPP_INCLUDE_DIR "${JSONCPP_ROOT}/include")
set(JSONCPP_LIBRARY "${JSONCPP_ROOT}/lib/libjsoncpp.dylib")

# If jsoncpp is not found, manually set it
include_directories(${CURL_INCLUDE_DIR} ${JSONCPP_INCLUDE_DIR})

# Manually link CURL and JSONCPP
target_link_libraries(${CMAKE_PROJECT_NAME}
        ${CURL_LIBRARY}
        ${JSONCPP_LIBRARY}
        android
        log)

# Print paths for debugging
message(STATUS "CURL_ROOT: ${CURL_ROOT}")
message(STATUS "JSONCPP_ROOT: ${JSONCPP_ROOT}")
