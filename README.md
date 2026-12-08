# Offline test-ID provider

An explicit JNI fixture generator for an application you control. It creates 16 lowercase hexadecimal characters from eight random bytes. It does not read, change or intercept Android's device identity or other applications' methods.

## Build

Open Actions, select **Build offline test library**, and run it manually. The workflow builds `libpatcher.so` for arm64-v8a and armeabi-v7a (API 21), using Android NDK 27.2.12479018. Download the artifact for the corresponding ABI.

For a local NDK build:
```sh
cmake -S . -B build/android -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake" -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-21 -DCMAKE_BUILD_TYPE=Release
cmake --build build/android
```

## Usage in a standalone QA app

Include `java/com/example/offlineqa/TestIdProvider.java` in the debug/test source set of your own app and package the appropriate library under its JNI libraries directory. Call `TestIdProvider.generate()` explicitly when a synthetic fixture is needed. The Java package is independent of the application's applicationId. The native method samples independently on each call, so collisions are possible. An entropy read failure raises an exception.

This library is not a runtime hook, does not modify existing smali, and is not a substitute for a real device identifier in production.

## Host tests

```sh
cmake -S . -B build/host -DCMAKE_BUILD_TYPE=Release
cmake --build build/host
ctest --test-dir build/host --output-on-failure
```

Android JNI execution requires a separate device test.
