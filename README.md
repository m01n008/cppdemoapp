# Android JNI / C++ Demo

A hands-on demo exploring the Android NDK and the JNI (Java Native Interface)
boundary: native C++ is called from the Kotlin/Android layer, performs work,
and returns results back to Java.

## What it does

A native C++ function (exposed to Android via JNI) performs an HTTP GET request,
parses the JSON response, and returns the data to the Kotlin layer as a
`java.util.ArrayList<String>`.

## How it works

- **C++ side (`app/src/main/cpp/native-lib.cpp`)**
  - Uses **libcurl** to perform the HTTP GET request.
  - Uses **jsoncpp** to parse the JSON response.
  - Exposes a JNI entry point with the correct `extern "C"` /
    `JNIEXPORT` / `JNICALL` signature.
  - Constructs a Java `ArrayList` from native code (`FindClass`,
    `GetMethodID`, `NewObject`, `CallBooleanMethod`, `NewStringUTF`)
    and manages local references explicitly (`DeleteLocalRef`).

- **Kotlin side (`app/src/main/java/com/cypherbyte/cppdemoapp/`)**
  - Loads the native library and calls the JNI function, then displays
    the returned list.

- **Build**
  - CMake (`app/src/main/cpp/CMakeLists.txt`) configures the native build
    via the Android NDK, targeting `arm64-v8a` and `armeabi-v7a`.

## Purpose

Built as a personal study of crossing the Java/native boundary with JNI:
calling C++ from Android, integrating native libraries (libcurl, jsoncpp),
and correctly handling JNI references and object construction. It's a
learning/demo project rather than production code.

## Tech

Kotlin · C++17 · JNI · Android NDK · CMake · libcurl · jsoncpp

## Build & run

Open in Android Studio (with the NDK and CMake installed via the SDK Manager),
let Gradle sync, and run on a device or emulator.
