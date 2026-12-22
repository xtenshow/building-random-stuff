# MonetLoader Alpha Mobile 1.6 — GitHub Actions build

This branch builds the complete vendored MonetLoaderOSS 3.8.0 source snapshot
with the Alpha-specific compatibility patches.

Pinned upstream commit: 9fa9fdb305634e6012734e7e10c38bb9bff2a9cd

Targets:
- arm64-v8a
- armeabi-v7a

Each ABI produces a separate GitHub Actions artifact ZIP containing:
- libmonetloader.so
- libluajit-5.1.so
- libc++_shared.so
- MonetLoader dist data and example scripts
- Persian integration notes

This is a native library bundle. It does not repackage or sign the original
Alpha APK. Runtime behavior must be validated on an Alpha Mobile device.
