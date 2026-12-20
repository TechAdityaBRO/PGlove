use std::{env, fs, path::{Path, PathBuf}, process::ExitCode};

#[derive(Clone, Copy)]
enum Platform { Windows, Linux, MacOS }

fn platform() -> Platform {
    if cfg!(target_os = "windows") { Platform::Windows }
    else if cfg!(target_os = "macos") { Platform::MacOS }
    else { Platform::Linux }
}

fn required_files(root: &Path, target: Platform) -> Vec<PathBuf> {
    let mut files = vec![PathBuf::from("Resources/icudtl.dat")];
    match target {
        Platform::Windows => files.extend([
            "libcef.dll", "chrome_elf.dll", "icudtl.dat", "libEGL.dll",
            "libGLESv2.dll", "snapshot_blob.bin", "v8_context_snapshot.bin",
            "PGloveSubprocess.exe"
        ].iter().map(PathBuf::from)),
        Platform::Linux => files.extend([
            "libcef.so", "chrome-sandbox", "icudtl.dat",
            "snapshot_blob.bin", "v8_context_snapshot.bin", "pglove_subprocess"
        ].iter().map(PathBuf::from)),
        Platform::MacOS => files.extend([
            "Chromium Embedded Framework.framework/Chromium Embedded Framework",
            "PGloveSubprocess.app/Contents/MacOS/PGloveSubprocess",
            "Resources/icudtl.dat"
        ].iter().map(PathBuf::from)),
    }
    files.into_iter().map(|p| root.join(p)).collect()
}

fn main() -> ExitCode {
    let mut args = env::args_os().skip(1);
    let root = args.next().map(PathBuf::from).or_else(|| env::var_os("PGLOVE_CEF_DIR").map(PathBuf::from));
    let Some(root) = root else {
        eprintln!("Usage: pglove-engine-check <cef-runtime-directory> (or set PGLOVE_CEF_DIR)");
        return ExitCode::from(2);
    };
    if !root.is_dir() {
        eprintln!("CEF runtime directory does not exist: {}", root.display());
        return ExitCode::from(2);
    }

    let mut missing = Vec::new();
    for path in required_files(&root, platform()) {
        if !path.is_file() { missing.push(path); }
    }
    if missing.is_empty() {
        println!("CEF runtime file checklist passed for {}", root.display());
        println!("Note: this checks file presence only; it does not prove ABI compatibility or successful startup.");
        ExitCode::SUCCESS
    } else {
        eprintln!("CEF runtime bundle is incomplete. Missing {} required file(s):", missing.len());
        for path in missing { eprintln!("  - {}", path.display()); }
        ExitCode::from(1)
    }
}
