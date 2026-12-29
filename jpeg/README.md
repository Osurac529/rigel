# How To Build

1. Download libjpeg-turbo-3.2.2
1. Make a build directory inside  the libjpeg-turbo-3.2.2 directory.
1. Run the `cmake` command (this will disable libspng and zlib inside libjpeg):
`cmake -G"Visual Studio 18 2026" -A x64 -DWITH_TURBOJPEG=OFF -DWITH_TOOLS=OFF -DENABLE_SHARED=OFF -DENABLE_STATIC=ON ..`
1. Create an empty project named `jpeg` in the root of the rigel repository.
1. Copy any project settings from what cmake created here `build/jpeg-static.vcxproj`.
1. Copy `jversion.h`,`jconfig.h`, and `jconfigint.h` from the cmake `build` directory to the `rigel/jpeg` directory.
1. The `spng` directory under `libjpeg-turbo-3.2.2/src` can cause trouble with the separate `spng` library. Make sure that the separate `spng` directory is in the include list before any of the jpeg include directories to fix that.
