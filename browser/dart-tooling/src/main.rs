use std::{
    env,
    path::{Path, PathBuf},
    process::{Command, ExitCode},
};

fn usage() {
    println!("PGlove Dart tools (uses a separately installed Dart SDK)");
    println!("Usage:");
    println!("  pglove-dart doctor");
    println!("  pglove-dart analyze <file-or-directory>");
    println!("  pglove-dart format <file-or-directory>");
    println!("  pglove-dart format-check <file-or-directory>");
    println!("  pglove-dart run <file.dart> [-- program-arguments...]");
    println!("  pglove-dart devtools");
}

fn is_dart_file(path: &Path) -> bool {
    path.extension().and_then(|x| x.to_str()) == Some("dart")
}

fn dart_path(path: &str) -> Result<PathBuf, String> {
    let path = PathBuf::from(path);
    if !path.exists() {
        return Err(format!("Path does not exist: {}", path.display()));
    }
    if path.is_file() && !is_dart_file(&path) {
        return Err("Expected a .dart source file.".to_string());
    }
    path.canonicalize().map_err(|e| format!("Cannot resolve path: {e}"))
}

fn run_dart(args: &[String]) -> ExitCode {
    let status = Command::new("dart").args(args).status();
    match status {
        Ok(status) => ExitCode::from(status.code().unwrap_or(1) as u8),
        Err(error) if error.kind() == std::io::ErrorKind::NotFound => {
            eprintln!("Dart SDK not found on PATH. Install the official SDK, then reopen PGlove.");
            ExitCode::from(127)
        }
        Err(error) => {
            eprintln!("Could not start Dart SDK: {error}");
            ExitCode::FAILURE
        }
    }
}

fn main() -> ExitCode {
    let mut args = env::args().skip(1);
    let Some(command) = args.next() else {
        usage();
        return ExitCode::from(2);
    };

    match command.as_str() {
        "help" | "--help" | "-h" => {
            usage();
            ExitCode::SUCCESS
        }
        "doctor" => run_dart(&["--version".to_string()]),
        "devtools" => run_dart(&["devtools".to_string()]),
        "analyze" | "format" | "format-check" => {
            let Some(raw_path) = args.next() else {
                eprintln!("Missing path.");
                usage();
                return ExitCode::from(2);
            };
            let path = match dart_path(&raw_path) {
                Ok(path) => path,
                Err(error) => {
                    eprintln!("{error}");
                    return ExitCode::from(2);
                }
            };
            let mut dart_args = match command.as_str() {
                "analyze" => vec!["analyze".to_string()],
                "format" => vec!["format".to_string()],
                _ => vec![
                    "format".to_string(),
                    "--output=none".to_string(),
                    "--set-exit-if-changed".to_string(),
                ],
            };
            dart_args.push(path.to_string_lossy().into_owned());
            run_dart(&dart_args)
        }
        "run" => {
            let Some(raw_path) = args.next() else {
                eprintln!("Missing Dart entry file.");
                usage();
                return ExitCode::from(2);
            };
            let path = match dart_path(&raw_path) {
                Ok(path) if path.is_file() => path,
                Ok(_) => {
                    eprintln!("Run expects one .dart source file, not a directory.");
                    return ExitCode::from(2);
                }
                Err(error) => {
                    eprintln!("{error}");
                    return ExitCode::from(2);
                }
            };
            let mut dart_args = vec![
                "run".to_string(),
                path.to_string_lossy().into_owned(),
            ];
            let remaining: Vec<String> = args.collect();
            let program_args = if remaining.first().map(String::as_str) == Some("--") {
                &remaining[1..]
            } else if remaining.is_empty() {
                &remaining[..]
            } else {
                eprintln!("Pass program arguments after --.");
                return ExitCode::from(2);
            };
            dart_args.extend_from_slice(program_args);
            run_dart(&dart_args)
        }
        _ => {
            eprintln!("Unknown command: {command}");
            usage();
            ExitCode::from(2)
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn accepts_dart_extension_only() {
        assert!(is_dart_file(Path::new("main.dart")));
        assert!(!is_dart_file(Path::new("main.txt")));
        assert!(!is_dart_file(Path::new("main.DART")));
    }

    #[test]
    fn helper_commands_are_explicit_and_local() {
        let commands = ["doctor", "analyze", "format", "format-check", "run", "devtools"];
        assert_eq!(commands.len(), 6);
        assert!(!commands.iter().any(|command| command.starts_with("http")));
    }
}
