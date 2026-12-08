# Changelog

All notable changes to Volcano Launcher are documented here.

## [Unreleased]

### Added
- Live 3D skin preview updates when selecting or importing a skin from a file, URL, or Minecraft username.

### Fixed
- Music streaming buttons open Spotify, YouTube Music, and YouTube in the system browser instead of an embedded Chromium view.
- Added Qt Multimedia to Nix build and runtime dependencies so the Music dialog can initialize correctly.

### Fixed
- Reworked the Music streaming section to open Spotify, YouTube Music, and YouTube in the system's default browser instead of embedding Qt WebEngine. This avoids the embedded-browser path associated with crashes on some Linux setups.
- Kept the built-in local music player available, including playlist controls and volume adjustment.

## [1.0.0] - 2026-12-08

### Added
- Public release packages for Linux x86_64 and Windows x86_64.
- Linux AppImage and portable Qt6 package.
- Windows MSVC and portable ZIP packages.

### Changed
- Rebranded the launcher as **Volcano Launcher**.
- Updated Linux desktop-entry metadata to use the Volcano Launcher identity.
- Limited official release builds to Linux x86_64 and Windows x86_64. macOS and ARM64 release targets are not included.

### Fixed
- Corrected release packaging and asset names so the available Linux and Windows packages are published successfully.
- Fixed Windows build issues involving the audio-volume float literal and a shadowed wobble-effect variable.

### Notes
- The Windows release is provided as ZIP packages; a Windows installer executable is not included in this release.
