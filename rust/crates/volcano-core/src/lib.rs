//! Lightweight, dependency-free primitives for the Volcano Launcher Rust engine.
//!
//! This crate intentionally starts with standard-library-only functionality.
//! It stays separate from the Qt application until each subsystem is ready
//! to be integrated and tested.

use std::fs;
use std::io;
use std::path::{Path, PathBuf};

/// Important directories used by a Volcano-compatible launcher installation.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct LauncherPaths {
    pub data_dir: PathBuf,
    pub instances_dir: PathBuf,
    pub cache_dir: PathBuf,
}

impl LauncherPaths {
    /// Resolve paths using the platform's conventional per-user data directory.
    pub fn discover() -> io::Result<Self> {
        let home = home_dir()?;

        #[cfg(target_os = "windows")]
        let data_dir = std::env::var_os("APPDATA")
            .map(PathBuf::from)
            .unwrap_or_else(|| home.join("AppData").join("Roaming"))
            .join("VolcanoLauncher");

        #[cfg(target_os = "macos")]
        let data_dir = home
            .join("Library")
            .join("Application Support")
            .join("VolcanoLauncher");

        #[cfg(all(unix, not(target_os = "macos")))]
        let data_dir = std::env::var_os("XDG_DATA_HOME")
            .map(PathBuf::from)
            .unwrap_or_else(|| home.join(".local").join("share"))
            .join("volcanolauncher");

        #[cfg(not(any(unix, target_os = "windows")))]
        let data_dir = home.join(".volcanolauncher");

        Ok(Self::from_data_dir(data_dir))
    }

    /// Build paths from an explicit data directory (portable mode and tests).
    pub fn from_data_dir(data_dir: PathBuf) -> Self {
        Self {
            instances_dir: data_dir.join("instances"),
            cache_dir: data_dir.join("cache"),
            data_dir,
        }
    }

    /// Create directories owned by Volcano. Existing user data is untouched.
    pub fn create_owned_dirs(&self) -> io::Result<()> {
        fs::create_dir_all(&self.instances_dir)?;
        fs::create_dir_all(&self.cache_dir)?;
        Ok(())
    }
}

fn home_dir() -> io::Result<PathBuf> {
    #[cfg(target_os = "windows")]
    let value = std::env::var_os("USERPROFILE");

    #[cfg(not(target_os = "windows"))]
    let value = std::env::var_os("HOME");

    value.map(PathBuf::from).ok_or_else(|| {
        io::Error::new(io::ErrorKind::NotFound, "could not determine the user home directory")
    })
}

/// A discovered instance directory. Discovery does not modify its contents.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct InstanceEntry {
    pub name: String,
    pub path: PathBuf,
    pub minecraft_dir: PathBuf,
}

/// Read common Prism/Freesm instance folders containing a .minecraft directory.
pub fn discover_instances(instances_dir: &Path) -> io::Result<Vec<InstanceEntry>> {
    let mut entries = Vec::new();

    if !instances_dir.exists() {
        return Ok(entries);
    }

    for item in fs::read_dir(instances_dir)? {
        let item = item?;
        let path = item.path();
        if !item.file_type()?.is_dir() {
            continue;
        }

        let minecraft_dir = path.join(".minecraft");
        if !minecraft_dir.is_dir() {
            continue;
        }

        let name = item.file_name().to_string_lossy().into_owned();
        entries.push(InstanceEntry { name, path, minecraft_dir });
    }

    entries.sort_by(|a, b| a.name.to_lowercase().cmp(&b.name.to_lowercase()));
    Ok(entries)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn paths_are_derived_from_data_directory() {
        let paths = LauncherPaths::from_data_dir(PathBuf::from("/tmp/volcano-test"));
        assert_eq!(paths.instances_dir, PathBuf::from("/tmp/volcano-test/instances"));
        assert_eq!(paths.cache_dir, PathBuf::from("/tmp/volcano-test/cache"));
    }

    #[test]
    fn missing_instances_directory_is_empty() {
        let root = std::env::temp_dir().join(format!("volcano-core-missing-{}", std::process::id()));
        let _ = fs::remove_dir_all(&root);
        assert!(discover_instances(&root).unwrap().is_empty());
    }
}
