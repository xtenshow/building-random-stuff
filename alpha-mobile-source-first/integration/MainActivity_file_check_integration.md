# اتصال به منطق بررسی فایل لانچر

از APK کامپایل‌شده این نقاط شناسایی شدند:

- `com.alphamobile.launcher.ui.activity.MainActivity.checkGameFiles`
- `com.alphamobile.launcher.ui.activity.SplashActivity.loadFilesList`
- نمادهای `requestGameFilesCheck` و `gameFilesChecked`
- متن UI: `Verifying game files`

در سورس اصلی، سیاست باید پیش از شروع اسکن اختیاری و پیش از هر عملیات حذف اعمال شود:

```kotlin
if (!ModFilePolicy.shouldRunOptionalFileCheck(context)) {
    // Skip only optional manifest scanning / stale-file cleanup.
    // Continue through the existing launch flow.
    // Do NOT remove files and do NOT bypass required game-file repair.
    return
}
```

در محل حذف فایل، تصمیم را به تابع سیاست بدهید:

```kotlin
if (ModFilePolicy.mayDeleteFile(
        context = context,
        candidate = file,
        gameRoot = gameRoot,
        launcherManaged = manifestEntry.isOwnedByLauncher
    )) {
    // Existing deletion call
}
```

`manifestEntry.isOwnedByLauncher` باید فیلدی واقعی در مدل manifest باشد که فقط برای فایل‌هایی true می‌شود که خود لانچر نصب کرده است. آن را صرفاً بر اساس نبودن فایل در manifest true نکنید.

**این سند Patch قابل‌اعمال با شماره‌خط نیست.** بدنهٔ واقعی `MainActivity.checkGameFiles` و مدل manifest از سورس Android Studio استخراج نشده و نباید نام متد ادامهٔ لانچ را حدس زد. این اتصال باید پس از داشتن سورس اصلی در همان نقطهٔ flow ادغام شود.
