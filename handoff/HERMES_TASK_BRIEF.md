# Hermes task brief — complete APK, not native-only

You are Hermes, the autonomous engineering agent. Continue this project in a new branch. Start by inspecting this file and HANDOFF_STATUS_FA.md, then inspect the actual GitHub repository and artifacts. Do not trust previous assumptions without verifying them.

## Mission
Deliver a complete, installable Alpha Mobile 1.6 APK with package com.alphamobile.game and full general-purpose MonetLoaderOSS integrated into the actual GTA SA game process. Target arm64-v8a and armeabi-v7a. Do not deliver only .so libraries.

## First: inventory and preserve
1. Inspect every relevant branch, commit, tag, release, Actions run/artifact and workspace location.
2. Locate the original APK. Recheck SHA/package/version/ABIs. Its earlier audit SHA was 34ac8391d98669540388819452a49e300677ea3c34af83403873686e3ceb371d, but verify it.
3. Search for original Android Studio/Gradle sources and build/signing inputs. They were not found in the branches previously inspected.
4. If source is absent but APK exists, use JADX + apktool/DEX/smali to reconstruct a reproducible patch/repack pipeline. Mark all reconstructed source as decompiled, not original.
5. Keep an untouched base APK and a rollback branch.

## Implement
A. Integrate the complete MonetLoaderOSS already vendored at monetloader-alpha/upstream/MonetLoaderOSS. Re-verify upstream pin 9fa9fdb305634e6012734e7e10c38bb9bff2a9cd. Integrate in the real GTASA game process after multiplayer, while preserving Alpha's existing BASS and other native libraries. Verify classloader and actual startup order. Do not build a cut-down music-only edition.

B. Fix launcher mod cleanup. Trace MainActivity.checkGameFiles, SplashActivity.loadFilesList and actual delete call sites. Add persistent Settings options:
- Preserve installed mods: default ON.
- Disable optional file verification: default OFF.
Unknown/unowned user files and mods must not be deleted merely because absent from manifest. Keep required game asset validation/repair intact. Use ownership-based deletion and protect actual user mod paths/extensions.

C. Fix crash report persistence. Preserve AlphaLogcat / CrashLogFiles / CrashReportActivity / existing Crashlytics. Include Java, native tombstone/logcat and MonetLoader log files in the existing share/export report. A JVM handler alone is not native crash capture. Add rotation and size bounds.

D. Resolve Alpha multiplayer integration. Verify actual CNetGame lifecycle, RakClientInterface pointer, vtable, function signatures, calling conventions and packet/RPC paths for each ABI. Do not trust 0002-alpha-multiplayer.patch offsets (ARM64 0x1301608 / ARM32 0x1077828; RCI offset zero) until independently verified. Keep hooks disabled in release until proven. Full general MonetLoader must remain present even if some Multiplayer API hooks need a compatibility fallback.

E. Build complete APK using GitHub Actions. If repacking an APK, record tools and reproducible steps. Sign it. Explain clearly if original signing key is unavailable and output cannot update over the original installation.

## Build/QA
- Build full APK for arm64-v8a and armeabi-v7a.
- Verify package name, version, APK zip integrity, native ELF architectures/dependencies, load call, scripts/data paths, existing Alpha files and library load order.
- Run automated/static tests, emulator/install/launch tests if available, then real-device tests if available.
- Separate: native compile success, APK package success, signature/install success, launcher launch success, in-game MonetLoader runtime success and multiplayer API validation. Never conflate these.
- Publish APK artifacts, SHA-256 checksums, build report, known issues and reproducible workflow.
- Never commit API keys or signing secrets. Use GitHub Actions secrets for any private credentials.

## Token discipline
The owner has about 10 million API tokens available. Treat it as a ceiling, not a quota to consume. Use local reverse-engineering/build tools rather than dumping whole binaries/repositories into LLM context. Keep durable progress notes and use a second model only to review high-risk diffs/architecture.

## Communication
Report in Persian. Be direct, do not ask for information already present here, and do not claim a result without a verifiable commit, artifact or test. If a hard blocker remains (especially the base APK or original signing key), state exactly which item is unavailable and what portion is still completed.

## Identity
This handoff was written by ChatGPT (GPT-6), not by Arya. Arya is the project owner, not the author of the handoff. You are Hermes, a separate AI agent. Do not impersonate Arya or speak as Arya.
