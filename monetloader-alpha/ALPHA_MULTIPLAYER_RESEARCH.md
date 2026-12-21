# Alpha Mobile Multiplayer Compatibility Research

## Scope

Target APK: `APK_AlphaMobile.apk` (package `com.alphamobile.game`, version 1.6 / versionCode 1601).

The APK contains both:
- `lib/armeabi-v7a/libmultiplayer.so`
- `lib/arm64-v8a/libmultiplayer.so`

It also includes `libshadowhook.so` and `libbass.so` for both ABIs.

## Corrected finding: Alpha is a SA-MP/RakNet-derived client

The dynamic symbol table is heavily stripped and mainly exposes JNI entry points. That does **not** mean the multiplayer library lacks SA-MP internals.

Static string/RTTI evidence in both `libmultiplayer.so` builds includes:
- `CNetGame::Reset()`
- `CNetGame::~CNetGame()`
- RTTI/type names `RakClientInterface`, `RakClient`, `RakPeerInterface`, and `RakPeer`
- RPC registration strings such as `Registering RPC's..`, `Registering ScriptRPC's..`, `RPC: InitGame`, `RPC: ServerJoin`, and player/vehicle RPC names
- RakNet connection and packet-processing log strings

This establishes that the library contains SA-MP/RakNet-derived machinery. The earlier assumption that it was merely a generic multiplayer library was too strong.

## Why MonetLoader's stock Multiplayer profile still cannot be copied as-is

MonetLoader's current 32-bit default profile expects a particular build's ARM signatures:

- NetGame constructor pattern: `F0B503AF2DE9000788B00D46????9146????0446002079447A44`
- Receive-ignore-RPC pattern: `F0B503AF2DE900????B004460068C16A20468847`
- RakClientInterface offset: `528`

Both byte patterns were checked against the extracted Alpha `libmultiplayer.so` files and were not found. The `528` object offset belongs to the stock profile and is not validated for Alpha.

The issue is therefore **not absence of SA-MP**. The issue is that Alpha's Multiplayer binary is a different build with hidden/stripped native symbols and an internal layout that has not yet been mapped.

## Required Alpha backend work

For each ABI separately:

1. Identify the Alpha `CNetGame` constructor and a stable hook point around NetGame creation.
2. Identify the receive path used by the Alpha RakNet client, including the equivalent of MonetLoader's receive-ignore-RPC hook.
3. Recover and validate the `RakClientInterface` pointer location in the NetGame object. Do not assume the stock offset.
4. Verify the actual vtable signatures and calling conventions before applying RakHook.
5. Verify incoming/outgoing packet and RPC interception while connected to a test server.
6. Only then enable `isSampAvailable()`, `onReceivePacket`, `onReceiveRpc`, `onSendPacket`, `onSendRpc`, and NetInfo population for Alpha.

The existing MonetLoader `rakhook`, `netinfo`, and Lua API implementation should be reused where the Alpha object and vtable contracts match. Avoid replacing those systems with a reduced music-only implementation.

## Existing Alpha JNI surface

Exported JNI names include:
- `Java_com_alphamobile_game_core_Samp_initSAMP`
- `Java_com_alphamobile_game_core_Samp_00024Companion_sendCommand`
- `Java_com_alphamobile_game_gui_NativeGui_00024Companion_nativeSendPacket`

These are useful clues about Alpha's Java/native boundary, but they are not by themselves substitutes for the RakNet receive/send hooks required by MonetLoader's complete Multiplayer API.

## Build policy

The complete upstream source is already vendored in this repository. The native build workflow is gated by `monetloader-alpha/SOURCE_READY` so it does not publish an upstream-only build as an Alpha-integrated result.
