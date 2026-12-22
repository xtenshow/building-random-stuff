# اتصال گزینه‌ها به Settings

فایل XML این بسته از `SwitchPreferenceCompat` استفاده می‌کند. آن را به صفحهٔ تنظیمات لانچر اضافه کنید. چون `ModFilePolicy` از SharedPreferences پیش‌فرض اندروید می‌خواند، Preference screen نیز باید روی همان فایل پیش‌فرض باقی بماند. اگر لانچر نام جداگانه‌ای برای SharedPreferences انتخاب کرده، نام فایل را در helper و PreferenceManager یکسان کنید.

کلیدها:
- `preserve_user_mods` با مقدار پیش‌فرض `true`
- `disable_optional_file_check` با مقدار پیش‌فرض `false`

نمونهٔ خواندن تنظیمات:

```kotlin
val preserveMods = ModFilePolicy.preserveUserMods(requireContext())
val shouldRunScan = ModFilePolicy.shouldRunOptionalFileCheck(requireContext())
```

این دو کلید فقط وقتی اثر دارند که منطق `MainActivity.checkGameFiles` و مسیر حذف فایل به helper متصل شوند. صرف اضافه‌کردن XML، رفتار لانچر را تغییر نمی‌دهد.
