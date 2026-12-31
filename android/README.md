# PGlove for Android

PGlove Android is a native Kotlin application using Android System WebView,
backed by the Chromium component supplied and updated by the device. It does
not bundle desktop CEF.

## Current browser features

- Multiple tabs with independent WebView instances, tab switching and close controls.
- Restores the open tab URLs and selected tab after activity recreation.
- Address/search navigation, back, forward, reload and home controls.
- HTTP/HTTPS file downloads through Android DownloadManager.
- Download names are reduced to a single safe path component before being saved.
- Safe Browsing is enabled where supported by the installed WebView provider.

Downloads on Android 10 and newer are placed in the public Downloads directory.
On older Android versions they are placed in PGlove's app-specific Downloads
directory to avoid requesting broad storage permissions. DownloadManager shows
the system download notification.

## Build a local debug APK

Requirements: JDK 17, Android SDK platform 35, build-tools 35.0.0 and Gradle 8.9.

```sh
gradle -p android :app:testDebugUnitTest :app:assembleDebug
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
- Android WebView Safe Browsing enabled where supported.
- File and content access disabled; mixed content blocked.
- JavaScript enabled for modern websites, without a JavaScript-to-native bridge.
- Popups and automatic new windows disabled.
- Downloads accept only HTTP/HTTPS URLs and use sanitized filenames.
- No browsing-history upload or telemetry.

## Current limitations

Android uses the system WebView provider, so engine versions and capabilities
depend on the device. Tabs currently restore their last URLs, not full navigation
back/forward history. Bookmarks, persistent history, ad/tracker filtering, sync,
site permission prompts and a production update-signing key are not yet
implemented. Test on real devices before broad distribution.
