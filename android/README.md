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

## Release APK signing

Prerelease builds use a temporary CI signing key. Those APKs are installable,
but later prerelease APKs will have a different signer and cannot update them
in place. Users must uninstall an earlier temporary-key build before installing
a newer one.

Stable releases require one persistent Android signing identity so future APKs
can update existing installations. Before selecting the `stable` release channel,
configure these GitHub Actions repository secrets:

- `ANDROID_KEYSTORE_BASE64`: base64-encoded contents of the release `.jks` file.
- `ANDROID_KEYSTORE_PASSWORD`: keystore password.
- `ANDROID_KEY_ALIAS`: signing key alias.
- `ANDROID_KEY_PASSWORD`: key password.

Keep the keystore and passwords private, back them up securely, and never commit
them to the repository. The release workflow validates that all four secrets are
present before it creates the stable tag, then signs and verifies the APK using
the persistent key. If the secrets are missing, the stable release is blocked.

To encode an existing keystore for the `ANDROID_KEYSTORE_BASE64` secret, use
`base64 -w 0 pglove-release.jks` on Linux. On macOS, use
`base64 < pglove-release.jks | tr -d '\\n'`. Create a keystore only once for
the production signing identity and retain it for all future updates.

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
