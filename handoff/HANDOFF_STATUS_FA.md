# وضعیت فنی پروژه — ۲۲ دسامبر ۲۰۲۶

ریپازیتوری: xtenshow/building-random-stuff

## هدف نهایی
ساخت APK کامل و قابل نصب Alpha Mobile 1.6، package id برابر com.alphamobile.game، با MonetLoaderOSS کامل و عمومی (نه نسخهٔ مخصوص موزیک پلیر)، برای arm64-v8a و armeabi-v7a.

همچنین:
- گزینهٔ حفظ مودهای نصب‌شده در Settings، پیش‌فرض روشن.
- گزینهٔ خاموش‌کردن بررسی اختیاری فایل‌های اضافی، پیش‌فرض خاموش.
- فایل‌های ناشناس و user mods نباید صرفاً به‌دلیل نبودن در manifest حذف شوند.
- بررسی/بازیابی فایل‌های ضروری بازی باید باقی بماند.
- لاگر Alpha حفظ شود و گزارش Java، Native و MonetLoader پس از کرش قابل‌دسترسی و قابل‌اشتراک باشد.
- بیلد نهایی باید APK کامل باشد، نه فقط .so.

## سورس و شاخه‌ها

1. شاخهٔ Native build:
https://github.com/xtenshow/building-random-stuff/tree/monetloader-alpha-gh-build-20261222
Commit زمان بررسی: f2ec673b568e3044511412c65565478745abb8e1

سورس کامل MonetLoaderOSS در:
monetloader-alpha/upstream/MonetLoaderOSS/

Upstream:
https://github.com/xefinity/MonetLoaderOSS
Commit قفل‌شده:
9fa9fdb305634e6012734e7e10c38bb9bff2a9cd
نسخهٔ ثبت‌شده: 3.8.0
تعداد ثبت‌شده در snapshot: 2505 فایل + 172 دایرکتوری.

فایل‌های راهنما:
- monetloader-alpha/README.md
- monetloader-alpha/BUILD_README.md
- monetloader-alpha/ALPHA_MULTIPLAYER_RESEARCH.md
- .github/workflows/build-monetloader-alpha.yml

2. شاخهٔ قدیمی‌تر:
https://github.com/xtenshow/building-random-stuff/tree/monetloader-alpha-build

3. شاخهٔ helper scaffold:
https://github.com/xtenshow/building-random-stuff/tree/alpha-mobile-source-first-20261222

این شاخه سورس Android Studio لانچر نیست؛ فقط نمونه‌های Kotlin/XML و راهنمای ادغام پیشنهادی دارد. هیچ‌کدام به مسیر اصلی لانچر وصل نشده‌اند یا تست نشده‌اند. فایل SOURCE_STATUS.txt را ببینید.

4. شاخهٔ main مربوط به FakeFPS است و سورس اصلی Alpha در آن شناسایی نشده.

## کارهای واقعاً انجام‌شده

- سورس کامل upstream MonetLoaderOSS در مخزن vendored شد.
- Patch 0001 نام کتابخانهٔ Multiplayer را به libmultiplayer.so تغییر داده و signature/offsetهای upstream ناسازگار را خاموش می‌کند.
- Patch 0002 تلاش آزمایشی برای کشف CNetGame/RakClientInterface با offset دارد؛ **کاملاً runtime-unverified است**.
- Patch 0003 و تبدیل Python در workflow برای سازگاری sol2/Clang اضافه شده است.
- Workflow جداگانه برای arm64-v8a و armeabi-v7a با NDK 27.2.12479018، API 26، CMake 3.31.6 و Release ساخته شده.
- GitHub Actions Run شمارهٔ 50935872633 با نتیجهٔ success ثبت شده:
https://github.com/xtenshow/building-random-stuff/actions/runs/50935872633
- هر دو Job معماری ARM64 و ARM32 موفق بوده‌اند.
- Artifactها:
  - ARM64: ID 17496780551، نام MonetLoader-Alpha-1.6-arm64-v8a
  - ARM32: ID 17495641777، نام MonetLoader-Alpha-1.6-armeabi-v7a
- این Artifactها فقط Native bundle شامل libmonetloader.so، LuaJIT، libc++_shared و data/example هستند. ELFها بررسی شده‌اند.

## موارد انجام‌نشده

- APK کامل Alpha Mobile بازسازی/repack/امضا نشده.
- libmonetloader در GTASA داخل APK بارگذاری نشده.
- تست runtime روی دستگاه یا Emulator انجام نشده.
- Multiplayer Packet/RPC hook تأیید نشده.
- تغییر محافظت از مودها به file-check واقعی لانچر متصل نشده.
- گزینه‌های Settings فقط در scaffold هستند.
- CrashReportPersistence فقط نمونهٔ fallback JVM است؛ ادغام نشده و Native crash را به‌تنهایی نمی‌گیرد.
- پروژهٔ اصلی Android Studio/Gradle لانچر از مخزن پیدا نشده است.

## داده‌های APK از audit قبلی (باید دوباره تأیید شوند)

- APK_AlphaMobile.apk
- SHA-256: 34ac8391d98669540388819452a49e300677ea3c34af83403873686e3ceb371d
- package: com.alphamobile.game
- version 1.6 / versionCode 1601
- minSdk 26 / targetSdk 36
- ABIs: arm64-v8a و armeabi-v7a
- native libs شامل libGTASA.so، libmultiplayer.so، libbass.so، libshadowhook.so؛ ImmEmulatorJ قبلاً فقط در ARM32 دیده شد.
- ترتیب قبلی در com.alphamobile.game.core.GTASA: ImmEmulatorJ، GTASA، bass، nimautils، multiplayer.
- محل پیشنهادی MonetLoader بلافاصله پس از multiplayer است؛ smali واقعی باید دوباره بررسی شود.

APK در درخت GitHub بررسی‌شده پیدا نشده بود. Hermes باید کل branchها، releases، Actions artifacts و workspace را برای آن جست‌وجو کند. مشخصات فوق audit قبلی‌اند، نه تأیید دوباره.

## یافته‌های Multiplayer و ریسک Patch 0002

libmultiplayer.so شواهدی از SA-MP/RakNet دارد: RTTI/stringهای CNetGame، RakClientInterface، RakPeerInterface، RPC و packet processing. Signatureهای upstream MonetLoader برای NetGame ctor و ReceiveIgnoreRPC روی Alpha پیدا نشدند. نمادهای داخلی strip/private هستند.

Patch 0002 از این offsetها استفاده می‌کند:
- ARM64: 0x1301608
- ARM32: 0x1077828
و RCI offset را صفر می‌گذارد.

این فرضیه‌ها روی دستگاه تأیید نشده‌اند. آن‌ها را در Release فعال نکنید مگر اینکه با binary analysis و runtime تست مستقل اعتبارسنجی شوند. در صورت لزوم Patch را خاموش یا بازنویسی کنید.

## سرنخ‌های file-check و logger

file-check:
- MainActivity.checkGameFiles
- SplashActivity.loadFilesList
- requestGameFilesCheck / gameFilesChecked
- UI: Verifying game files

Crash:
- AlphaLogcat
- CrashLogFiles
- CrashReportActivity
- last_crash_report.txt
- LOGCAT.TXT / LOGCAT_PREV.TXT / LOGCAT_SNAPSHOT.TXT
- پیام‌های Crashlytics/Logcat

وجود نام‌ها به‌تنهایی محل حذف یا رفتار logger را ثابت نمی‌کند. DEX/smali باید trace شود. Handler جاوا به‌تنهایی Native crash را ذخیره نمی‌کند.

## الزام مهم امضای APK

اگر APK از smali/repack ساخته شود و keystore اصلی Alpha در دسترس نباشد، APK جدید را می‌توان با یک keystore جدید امضا کرد، اما احتمالاً نصب به‌روزرسانی روی نسخهٔ رسمی موجود ممکن نخواهد بود و uninstall/reinstall لازم می‌شود. این محدودیت را پیشاپیش گزارش کنید؛ کلید خصوصی/رمز را در Git commit نکنید.
