# PGlove for Android

Initial native Android application shell using Android WebView, backed by the
Chromium component supplied and updated by the device's Android System WebView
provider. It does not bundle desktop CEF.

## Build a debug APK

Requirements: JDK 17, Android SDK platform 35, build-tools 35.0.0 and Gradle 8.9.

```sh
gradle -p android :app:assembleDebug
```

Output: `android/app/build/outputs/apk/debug/app-debug.apk`.

GitHub Actions builds the debug APK when Android source changes. The artifact
is for development/testing, not a Play Store release.

## Security baseline

- Cleartext traffic disabled; normal page navigation limited to HTTP/HTTPS.
- Android WebView Safe Browsing enabled.
- File and content access disabled; mixed content blocked.
- JavaScript enabled for modern websites, without a JavaScript-to-native bridge.
- Popups and automatic new windows disabled.
- No browsing-history upload or telemetry.

## Current limitations

This is an initial single-tab shell. It does not yet implement tab management,
bookmarks, downloads, ad/tracker filtering, sync, custom certificates, or a
production signing/update pipeline. WebView engine versions depend on the
Android device's supported provider. Test on real devices before production use.
