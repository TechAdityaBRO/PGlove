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

## Build a signed release APK without repository secrets

The GitHub release workflow creates a temporary signing key on its runner,
builds the non-debug `release` variant, verifies its APK signature, and
publishes the standalone `.apk` file. No repository signing secrets or
committed keystore are required.

**Important limitation:** the CI key is intentionally temporary and is
discarded after each run. The APK is signed and installable, but a later build
will have a different signer, so Android will not accept it as an in-place
update over an earlier CI APK. Users must uninstall the previous CI build
before installing a newer one. This is suitable for preview/testing releases,
not a stable long-term update channel or Play Store publishing. A persistent
private key is required for compatible app updates.

To build locally, create your own key once and keep it private:

```sh
keytool -genkeypair -v -keystore pglove-release.jks -storetype JKS -keyalg RSA -keysize 2048 -validity 10000 -alias pglove
```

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
Keep your local keystore and passwords private and backed up securely.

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
