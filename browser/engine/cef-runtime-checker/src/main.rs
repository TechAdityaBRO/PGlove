use std::{env, path::{Path, PathBuf}, process::ExitCode};

#[derive(Clone, Copy)]
enum Platform { Windows, Linux, MacOS }

fn platform() -> Platform {
    if cfg!(target_os = "windows") { Platform::Windows }
    else if cfg!(target_os = "macos") { Platform::MacOS }
    else { Platform::Linux }
}

fn required_files(root: &Path, target: Platform) -> Vec<PathBuf> {
    let relative: &[&str] = match target {
        Platform::Windows => &[
            "libcef.dll", "chrome_elf.dll", "libEGL.dll", "libGLESv2.dll",
            "snapshot_blob.bin", "v8_context_snapshot.bin", "PGloveSubprocess.exe",
            "Resources/icudtl.dat", "Resources/resources.pak",
            "Resources/chrome_100_percent.pak", "Resources/chrome_200_percent.pak",
            "Resources/locales/en-US.pak"
        ],
        Platform::Linux => &[
            "libcef.so", "chrome-sandbox", "pglove_subprocess",
            "snapshot_blob.bin", "v8_context_snapshot.bin",
            "Resources/icudtl.dat", "Resources/resources.pak",
            "Resources/chrome_100_percent.pak", "Resources/chrome_200_percent.pak",
            "Resources/locales/en-US.pak"
        ],
        Platform::MacOS => &[
            "Chromium Embedded Framework.framework/Chromium Embedded Framework",
            "PGloveSubprocess.app/Contents/MacOS/PGloveSubprocess",
            "Chromium Embedded Framework.framework/Resources/icudtl.dat",
            "Chromium Embedded Framework.framework/Resources/resources.pak",
            "Chromium Embedded Framework.framework/Resources/locales/en-US.pak"
        ],
    };
    relative.iter().map(|item| root.join(item)).collect()
}

fn main() -> ExitCode {
    let root = env::args_os().nth(1).map(PathBuf::from)
        .or_else(|| env::var_os("PGLOVE_CEF_DIR").map(PathBuf::from));
    let Some(root) = root else {
        eprintln!("Usage: pglove-engine-check <cef-runtime-directory> (or set PGLOVE_CEF_DIR)");
        return ExitCode::from(2);
    };
    if !root.is_dir() {
        eprintln!("CEF runtime directory does not exist: {}", root.display());
        return ExitCode::from(2);
    }

    let missing: Vec<_> = required_files(&root, platform()).into_iter()
        .filter(|path| !path.is_file()).collect();
    if missing.is_empty() {
        println!("CEF runtime file checklist passed for {}", root.display());
        println!("File presence only: launch, ABI, sandbox and compatibility still require testing.");
        ExitCode::SUCCESS
    } else {
        eprintln!("CEF runtime bundle is incomplete. Missing {} required file(s):", missing.len());
        for path in missing { eprintln!("  - {}", path.display()); }
        ExitCode::from(1)
    }
}
