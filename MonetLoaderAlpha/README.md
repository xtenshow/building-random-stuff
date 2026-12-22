# MonetLoader Alpha Mobile CI

This branch builds MonetLoaderOSS 3.8.0 for Alpha Mobile 1.6.

- Upstream source: xefinity/MonetLoaderOSS
- Pinned source commit: 9fa9fdb305634e6012734e7e10c38bb9bff2a9cd
- Architectures: arm64-v8a and armeabi-v7a
- Build system: CMake + Android NDK
- Output: GitHub Actions artifacts (one ZIP per ABI)

The workflow validates and applies the Alpha-specific source patches before compiling.
The packages contain libmonetloader.so, the matching LuaJIT shared library,
libc++_shared.so, MonetLoader data, and an installation note.

This workflow builds native libraries only. It does not modify, repackage, or sign
APK_AlphaMobile.apk. Runtime testing on a device is still required.
