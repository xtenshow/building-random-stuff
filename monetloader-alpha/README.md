# Alpha Mobile × MonetLoader

This repository vendors the **complete MonetLoaderOSS 3.8.0 source tree** and is the working integration project for Alpha Mobile.

## Source status

The full upstream source snapshot is committed under:

`monetloader-alpha/upstream/MonetLoaderOSS/`

It includes the upstream root CMake project, all `cpp/` runtime and game/GUI/hook sources, the full `lib/` dependency tree, LuaJIT binaries for both Android ABIs, all `dist/` Lua libraries and the `example/` scripts. The upstream license and commit metadata are retained.

Snapshot:
- Upstream: https://github.com/xefinity/MonetLoaderOSS
- Commit: `9fa9fdb305634e6012734e7e10c38bb9bff2a9cd`
- Vendored entries: 2,677 (2,505 files and 172 directories)

## Alpha Mobile research

Alpha's APK provides `libGTASA.so` and `libmultiplayer.so` for both `armeabi-v7a` and `arm64-v8a`. It also provides `libbass.so` and `libbass_ssl.so` for both ABIs.

The multiplayer library contains SA-MP/RakNet-related runtime identifiers, including `CNetGame`, `RakClientInterface`, `RakPeerInterface`, and RPC registration strings. MonetLoader's stock 32-bit byte signatures do not match Alpha's library, so its NetGame and RakHook initialization cannot be enabled by simply changing the library filename. The exact Alpha constructor/receive-hook signatures and object offsets must be validated per ABI.

See `ALPHA_MULTIPLAYER_RESEARCH.md`.

## Build gate

The GitHub Actions build uses the vendored source path above. It is intentionally gated behind `monetloader-alpha/SOURCE_READY`; no native bundle should be built from the upstream snapshot alone before the Alpha integration source is complete.

The eventual output will contain the unpruned MonetLoader core for both ABIs, matching LuaJIT and C++ runtime dependencies, and the complete Lua `dist/` tree. Alpha's original BASS libraries must remain unchanged in the final APK.
