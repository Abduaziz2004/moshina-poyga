cmake_minimum_required(VERSION 3.16)
project(MoshinaPoyga LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()
if(MSVC)
  add_compile_options(/utf-8)
  add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
else()
  add_compile_options(-Wall)
endif()

# Hamma dastur to'g'ridan-to'g'ri build papkasiga tushadi
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}>")

# ---------- raylib 5.5: birinchi sozlashda internetdan o'zi yuklanadi (2-3 MB) ----------
# Versiyani o'zgartirmang: 6.0 ning Windows paketi Linux'dagi .exe yig'uvchi bilan ulanmaydi.
if(MSVC)
  set(RAYLIB_FILE raylib-5.5_win64_msvc16.zip)
  set(RAYLIB_HASH 8d046084d12353183e701ef4c9d276c21fcd3243c2a368091fabfb2769b8507c)
elseif(WIN32)
  set(RAYLIB_FILE raylib-5.5_win64_mingw-w64.zip)
  set(RAYLIB_HASH fe8feda1b92fc02826e2d19c631d648fd0563b93b144893fe18140e9fe4fb6fd)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  set(RAYLIB_FILE raylib-5.5_linux_amd64.tar.gz)
  set(RAYLIB_HASH 3d95ef03d5b38dfa55c0a16ca122d382134b078f0e5b270b52fe7eae0549c000)
else()
  message(FATAL_ERROR "Bu tizim uchun raylib paketi hali qo'shilmagan: ${CMAKE_SYSTEM_NAME}")
endif()

include(FetchContent)
if(POLICY CMP0135)
  cmake_policy(SET CMP0135 NEW)
endif()
FetchContent_Declare(raylib
  URL https://github.com/raysan5/raylib/releases/download/5.5/${RAYLIB_FILE}
  URL_HASH SHA256=${RAYLIB_HASH})
FetchContent_MakeAvailable(raylib)

add_library(raylib_ready INTERFACE)
target_include_directories(raylib_ready SYSTEM INTERFACE "${raylib_SOURCE_DIR}/include")
if(MSVC)
  target_link_libraries(raylib_ready INTERFACE
    "${raylib_SOURCE_DIR}/lib/raylib.lib" opengl32 gdi32 winmm user32 shell32)
elseif(WIN32)
  target_link_libraries(raylib_ready INTERFACE
    "${raylib_SOURCE_DIR}/lib/libraylib.a" opengl32 gdi32 winmm)
else()
  target_link_libraries(raylib_ready INTERFACE
    "${raylib_SOURCE_DIR}/lib/libraylib.a" m pthread dl)
endif()

# MinGW: hamma kutubxona .exe ichiga kiradi, yonida .dll kerak bo'lmaydi
if(MINGW)
  add_link_options(-static)
endif()

# ---------- Back end: o'yin mantig'i, raylib ishlatilmaydi ----------
add_library(core STATIC
  core/track.cpp
  core/car.cpp
  core/collision.cpp
  core/bot.cpp
  core/game.cpp)

# ---------- Front end: oyna, chizish, tugmalar, ovoz ----------
set(UI_FILES
  ui/main.cpp
  ui/input.cpp
  ui/draw.cpp
  ui/hud.cpp
  ui/menu.cpp
  ui/sound.cpp
  ui/save.cpp)

# Haqiqiy o'yin
add_executable(MoshinaPoyga ${UI_FILES})
target_link_libraries(MoshinaPoyga PRIVATE core raylib_ready)

# Soxta mantiqli o'yin: front end back endni kutmasdan ishlaydi
add_executable(SoxtaPoyga ${UI_FILES} ui/fake_game.cpp core/track.cpp)
target_link_libraries(SoxtaPoyga PRIVATE raylib_ready)
target_compile_definitions(SoxtaPoyga PRIVATE SOXTA)

# Windows'da o'yin ortida qora konsol oynasi ochilmasin
set_target_properties(MoshinaPoyga SoxtaPoyga PROPERTIES WIN32_EXECUTABLE ON)
if(MSVC)
  target_link_options(MoshinaPoyga PRIVATE /ENTRY:mainCRTStartup)
  target_link_options(SoxtaPoyga PRIVATE /ENTRY:mainCRTStartup)
endif()

# ---------- Testlar ----------
add_executable(test_core tests/test_core.cpp)
target_link_libraries(test_core PRIVATE core)
