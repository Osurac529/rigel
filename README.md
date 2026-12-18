This is a 3D engine that will be used in a game for windows, linux and android.

# Build Setup

## Dependencies
1. The wgpu-native implementation of WebGPU is being used. The prebuilt binaries are from the v29.0.1.1 release: https://github.com/gfx-rs/wgpu-native/releases
1. miniz 3.1.2 https://github.com/richgel999/miniz/releases/tag/3.1.2
1. libspng 0.7.4 https://libspng.org/download/
1. nlohmann/json 3.12.0 https://github.com/nlohmann/json/releases

## Windows

Both the debug and release builds should be downloaded and placed in a directory named "wgpu" that is two directories up from the solution's root directory.

Adding this to a vcxproj file makes custom build targets work much more reliably, without this, almost no matter what the `BeforeTargets` is set to, it will not obey it:

```
<DisableFastUpToDateCheck>true</DisableFastUpToDateCheck>
```

## Formatting
clang-format is used for formatting. On Windows the column marker needs to be kept in sync between .editorconfig and .clang-format. Windows also needs the "Max Line Length" extension in order for the column marker to be visible.