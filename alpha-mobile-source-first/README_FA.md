# سورس تغییرات Alpha Mobile + MonetLoader (Source First)

**این بسته سورس ادغام و تغییرات پیشنهادی است؛ APK ساخته نشده و هیچ بیلدی اجرا نشده است.**

## محتویات
- `src/main/java/com/alphamobile/launcher/mods/ModFilePolicy.kt`: محافظت از فایل‌های مود و کنترل اسکن اختیاری لانچر.
- `src/main/res/xml/alpha_file_protection_preferences.xml`: دو گزینهٔ تنظیمات.
- `src/main/java/com/alphamobile/launcher/crash/CrashReportPersistence.kt`: ذخیرهٔ stack trace کرش‌های Java/Kotlin و سپس واگذاری handler به Crashlytics/handler قبلی.
- `integration/GTASA.java.snippet`: بارگذاری Native MonetLoader بعد از Multiplayer.
- `integration/MainActivity_file_check_integration.md`: نقاط اتصال به منطق بررسی فایل.
- `docs/APK_findings.md`: یافته‌های قابل‌تأیید از APK.

## رفتار
1. `preserve_user_mods` پیش‌فرض true است. فایل‌های مود و فایل‌های ناشناس نباید به‌عنوان فایل اضافی قابل حذف تلقی شوند.
2. `disable_optional_file_check` پیش‌فرض false است. با روشن‌کردن آن، اسکن/پاک‌سازی اختیاری رد می‌شود؛ بررسی و بازیابی فایل‌های ضروری بازی مستقل باقی می‌ماند.
3. نبودن فایل در manifest به‌تنهایی مجوز حذف نیست؛ فقط فایل‌هایی که لانچر صراحتاً مالک آن‌هاست قابل حذف‌اند.
4. لاگر جدید جایگزین AlphaLogcat نمی‌شود. کرش native همچنان باید از مسیر logcat موجود ثبت شود.

## محدودیت سورس
فایل موجود، APK کامپایل‌شده بود، نه پروژهٔ Android Studio. APK شامل DEX، منابع و کتابخانه‌های native است؛ سورس اصلی Kotlin/Java و Gradle را در بر ندارد. بنابراین این بسته سورس ادغام و کدهای قابل بازبینی را فراهم می‌کند، اما ادعا نمی‌کند سورس اصیل کامل لانچر از APK بازیابی شده یا این قطعه‌ها به‌تنهایی قابل بیلد هستند.

سورس MonetLoaderOSS در `monetloader-alpha/upstream/MonetLoaderOSS` از قبل در همین ریپازیتوری موجود است و روی commit `9fa9fdb305634e6012734e7e10c38bb9bff2a9cd` قفل شده.

برای اتصال fallback کرش، راهنمای `integration/CrashReportPersistence_integration.md` را ببینید. این fallback باید بعد از راه‌اندازی Crashlytics نصب شود و فایلش به آرشیو اشتراک `CrashLogFiles` اضافه شود.
