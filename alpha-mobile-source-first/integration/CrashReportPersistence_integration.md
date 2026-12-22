# اتصال ذخیرهٔ کرش

APK فعلی از قبل `AlphaLogcat`، `CrashLogFiles` و مسیرهای ذخیرهٔ Logcat را دارد. آن‌ها باید فعال بمانند؛ این قطعه فقط fallback برای uncaught exceptionهای Java/Kotlin است و جایگزین ثبت Native crash نیست.

در `Application.onCreate()` و پس از راه‌اندازی Firebase/Crashlytics، این تابع را نصب کنید تا handler این بسته، handler قبلی را حفظ و فراخوانی کند:

```kotlin
CrashReportPersistence.install(this)
```

فایل fallback در مسیر app-private زیر ذخیره می‌شود:

```text
files/crash-reports/last_crash_report.txt
```

برای اینکه از همان گزینهٔ Share گزارش در Settings در دسترس باشد، `CrashLogFiles.writeShareArchive` باید فایل برگردانده‌شده توسط `CrashReportPersistence.getReportFile(context)` را هم به آرشیو گزارش اضافه کند.

این کد بدون اجرای بازی یا تولید crash آزمایش نشده است. برای Native crash همچنان باید فایل‌های `LOGCAT.TXT`, `LOGCAT_PREV.TXT` و `LOGCAT_SNAPSHOT.TXT` و handler فعلی Alpha بررسی شوند.
