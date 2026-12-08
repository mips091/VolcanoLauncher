# Volcano Rust Engine (early foundation)

This workspace is deliberately isolated from the existing CMake/Qt launcher.
The current Volcano application remains the production launcher; this Rust
crate is the first step of an incremental migration, not a replacement yet.

## Current scope

- Standard-library-only Rust crate (volcano-core).
- Platform-aware per-user data directory resolution.
- Volcano-owned instance/cache directory paths.
- Read-only discovery of common Prism/Freesm instance folders containing
  .minecraft.
- Unit tests for path derivation and missing instance directories.

## Build and test

From the repository root:

```sh
cargo test --manifest-path rust/Cargo.toml
cargo build --release --manifest-path rust/Cargo.toml
```

## Compatibility and safety

- Existing CMake/Qt build files are unchanged.
- Existing Freesm/Prism data is only inspected; discovery does not rename,
  rewrite, delete, or migrate anything.
- The Rust workspace has no third-party dependencies at this stage.
- Release profile enables thin LTO, one codegen unit, and binary stripping.

## Migration order

1. Paths and read-only instance discovery.
2. Instance metadata and configuration compatibility.
3. Download/cache services.
4. Java detection and process launch.
5. Authentication and modpack services.
6. Qt UI integration, followed by a separate evaluation of UI alternatives.

Each subsystem should replace an existing C++ path only after parity tests pass.
