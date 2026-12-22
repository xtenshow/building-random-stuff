# شواهد استخراج‌شده از APK Alpha Mobile 1.6

این یافته‌ها از نام کلاس‌ها/متدها و رشته‌های موجود در DEX و فایل‌های بسته‌بندی‌شده استخراج شده‌اند؛ جایگزین خواندن سورس اصلی نیستند.

## File check
- کلاس‌های مرتبط: `MainActivity`, `SplashActivity`
- نمادها: `checkGameFiles`, `loadFilesList`, `requestGameFilesCheck`, `gameFilesChecked`
- متن رابط: `Verifying game files`
- وجود این رشته‌ها به‌تنهایی ثابت نمی‌کند فایل‌های پاک‌شده دقیقاً کدام‌اند یا کد حذف در کدام مسیر اجرا می‌شود.

## Crash logging
- کلاس‌ها/رشته‌های موجود: `AlphaLogcat`, `CrashLogFiles.kt`, `CrashReportActivity`
- فایل قابل‌اشتراک: `last_crash_report.txt`
- آثار ذخیرهٔ Logcat: `LOGCAT.TXT`, `LOGCAT_PREV.TXT`, `LOGCAT_SNAPSHOT.TXT`
- متن موجود در APK: `NOTE: after a crash, share last_crash_report.txt via Settings.`
- رشتهٔ `Crash detected, sending Logcat to Crashlytics!` نیز وجود دارد.

نتیجه: لاگر موجود باید حفظ و آزمایش شود. `CrashReportPersistence.kt` در این بسته fallback برای استثناهای Java/Kotlin است و ادعای گرفتن همهٔ crashهای native را ندارد.

## MonetLoader
در Overlay قبلی، محل اتصال در `com.alphamobile.game.core.GTASA` مشخص شده است: بارگذاری `monetloader` بلافاصله بعد از `multiplayer`. سورس Native MonetLoader در شاخهٔ قبلی ریپازیتوری موجود است، اما Patch Multiplayer قبلی هنوز روی دستگاه/شبیه‌ساز runtime-تأیید نشده است.
