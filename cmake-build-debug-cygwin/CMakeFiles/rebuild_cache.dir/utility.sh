set -e

cd "/cygdrive/c/Users/tirea/CLionProjects/Assignment 2 back up/cmake-build-debug-cygwin"
/cygdrive/c/Users/tirea/AppData/Local/JetBrains/CLion2024.3/cygwin_cmake/bin/cmake.exe --regenerate-during-build -S$(CMAKE_SOURCE_DIR) -B$(CMAKE_BINARY_DIR)
