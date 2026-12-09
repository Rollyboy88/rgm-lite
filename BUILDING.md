# Building (64-bit)

This fork builds the native mod lib for **arm64-v8a** (64-bit) instead of the
original 32-bit build.

## What changed for 64-bit

| file | change |
|---|---|
| `app/src/main/jni/Application.mk` | `APP_ABI := arm64-v8a` |
| `app/build.gradle` | `abiFilters` defaults to `arm64-v8a` |
| `build.gradle` | `jcenter()` (shut down) → `mavenCentral()` |
| `gradle/wrapper/gradle-wrapper.jar` | added (was missing from the zip) |

The 32-bit build is still possible:

```bash
./gradlew assembleRelease -Pabi=armeabi-v7a
```

## Local build

Needs JDK 11, Android SDK 30 / build-tools 30.0.3 and NDK `21.3.6528147`.

```bash
chmod +x gradlew
./gradlew assembleRelease
# app/build/outputs/apk/release/app-release.apk
```

The release variant is signed with the local debug keystore (`signingConfig
signingConfigs.debug`), so the APK is installable as-is.

## GitHub Actions

`.github/workflows/build-apk.yml` runs on every push to `main` (and manually
via *Actions → Build APK → Run workflow*):

1. Temurin JDK 11
2. Android SDK platform 30 + build-tools 30.0.3 + NDK 21.3.6528147
3. `./gradlew assembleRelease`
4. uploads `app/build/outputs/apk/release/*.apk` as artifact
   `rgm-lite-arm64-release`

## Note on the patches

`app/src/main/jni/Main.cpp` contains hard-coded `MemoryPatch` offsets that
belong to the **32-bit PUBG Lite `libUE4.so`** this menu was made for. Building
the lib as 64-bit does not make those offsets valid for a 64-bit BGMI
`libUE4.so` — they have to be re-derived per game build/version. The 64-bit
build here is for the menu shell + arm64 `And64InlineHook` path; the patch
table still needs the target version's offsets.
