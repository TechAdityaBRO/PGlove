# PGlove for Android

PGlove Android is a native Kotlin application using Android System WebView,
backed by the Chromium component supplied and updated by the device. It does
not bundle desktop CEF.

## Build a local debug APK

Requirements: JDK 17, Android SDK platform 35, build-tools 35.0.0 and Gradle 8.9.

```sh
gradle -p android :app:assembleDebug
```

Output: `android/app/build/outputs/apk/debug/app-debug.apk`. This build is
for local development and testing only.

## Build a signed release APK

A release APK must use a persistent signing key. Do not generate a new key for
each build: Android will reject future updates signed with a different key.

Set these environment variables before running Gradle:

- `ANDROID_KEYSTORE_PATH`: path to your .jks keystore.
- `ANDROID_KEYSTORE_PASSWORD`: keystore password.
- `ANDROID_KEY_ALIAS`: key alias.
- `ANDROID_KEY_PASSWORD`: key password.

Then run:

```sh
gradle -p android :app:assembleRelease
```

Output: `android/app/build/outputs/apk/release/app-release.apk`.

The GitHub release workflow reads the same values from repository Actions
secrets named `ANDROID_KEYSTORE_BASE64`, `ANDROID_KEYSTORE_PASSWORD`,
`ANDROID_KEY_ALIAS`, and `ANDROID_KEY_PASSWORD`. The keystore itself is
base64-encoded into the first secret. Never commit the keystore or passwords.

## Security baseline

- Cleartext traffic disabled; normal page navigation limited to HTTP/HTTPS.
- Android WebView Safe Browsing enabled.
- File and content access disabled; mixed content blocked.
- JavaScript enabled for modern websites, without a JavaScript-to-native bridge.
- Popups and automatic new windows disabled.
- No browsing-history upload or telemetry.

## Current limitations

This is an initial single-tab shell. It does not yet implement tab management,
bookmarks, downloads, ad/tracker filtering, sync, or a production update
mechanism. WebView engine versions depend on the Android device's supported
provider. Test on real devices before broad distribution.
