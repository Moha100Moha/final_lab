cmake_minimum_required(VERSION 3.10)
project(Task3_ImageHash)

set(CMAKE_CXX_STANDARD 17)

# ── Find OpenCV ────────────────────────────────
find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

# ── OpenSSL paths for MINGW64 ──────────────────
# These are the default install paths from:
# pacman -S mingw-w64-x86_64-openssl
set(OPENSSL_ROOT_DIR "C:/msys64/mingw64")
set(OPENSSL_INCLUDE_DIR "C:/msys64/mingw64/include")
set(OPENSSL_LIBRARIES
    "C:/msys64/mingw64/lib/libssl.dll.a"
    "C:/msys64/mingw64/lib/libcrypto.dll.a"
)

include_directories(${OPENSSL_INCLUDE_DIR})

# ── Build ──────────────────────────────────────
add_executable(imagehash
    main.cpp
    hasher.cpp
)

target_link_libraries(imagehash
    ${OpenCV_LIBS}
    ${OPENSSL_LIBRARIES}
)