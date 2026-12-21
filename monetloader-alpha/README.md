# Alpha Mobile × MonetLoader

This branch builds the complete, unpruned MonetLoader 3.8.0 Android native core for both ABIs used by Alpha Mobile.

## What the workflow includes

- `libmonetloader.so` for `armeabi-v7a` and `arm64-v8a`
- Matching shared `libluajit-5.1.so` runtime libraries
- Matching Android NDK `libc++_shared.so`
- The complete upstream `dist/` Lua distribution, copied to
  `Android/media/com.alphamobile.game/monetloader/`
- An Alpha compatibility profile that does not invent Multiplayer offsets

Alpha's APK already contains `libbass.so` and `libbass_ssl.so` for both ABIs. The workflow preserves those original APK-provided dependencies rather than replacing them.

## Run and retrieve the build

A push to this branch runs `.github/workflows/build-monetloader-alpha.yml`. The ZIP is published as the GitHub Actions artifact:

`AlphaMobile-MonetLoader-NativeBundle`

## Important technical boundary

The workflow compiles MonetLoader's full core and packaged Lua modules. Alpha-specific RakHook, NetGame and RPC/packet interception are a separate compatibility backend. Until the exact Alpha `libmultiplayer.so` hook targets and object layouts are validated, the provided profile leaves those optional hooks inactive rather than using guessed offsets.

This is not yet a patched or signed Alpha APK. APK integration still requires adding the native libraries, adding the Java/Smali load call after Alpha's Multiplayer library is loaded, and copying the external MonetLoader data directory.
