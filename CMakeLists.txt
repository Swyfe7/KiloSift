cmake_minimum_required(VERSION 3.25)

project(
  KiloSift
  VERSION 0.1.0
  LANGUAGES CXX
)

set(APP_CXX_STANDARD "26" CACHE STRING "C++ standard (20, 23, or 26)")
set_property(CACHE APP_CXX_STANDARD PROPERTY STRINGS "20" "23" "26")
option(ENABLE_SANITIZERS "Enable ASan and UBSan" OFF)
option(BUILD_TESTING "Build test targets" ON)

set(CMAKE_CXX_STANDARD "${APP_CXX_STANDARD}")
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Build type" FORCE)
endif()

add_library(KiloSiftCore STATIC
  Core/includes/KiloSiftNS.hpp
  Core/includes/helpers.hpp
  Core/src/helpers.cpp
)

target_include_directories(KiloSiftCore PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/Core/includes"
)

if(MSVC)
  target_compile_options(KiloSiftCore PRIVATE /W4 /permissive-)
else()
  target_compile_options(KiloSiftCore PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(${PROJECT_NAME}
  Cli/main.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE KiloSiftCore)

if(WIN32)
  set(ICON_PATH "${CMAKE_CURRENT_SOURCE_DIR}/assets/kilosift.ico")
  set(RC_FILE "${CMAKE_CURRENT_BINARY_DIR}/version.rc")
  file(WRITE "${RC_FILE}" "
#include <winver.h>
IDI_ICON1 ICON \"${ICON_PATH}\"
VS_VERSION_INFO VERSIONINFO
 FILEVERSION ${PROJECT_VERSION_MAJOR},${PROJECT_VERSION_MINOR},${PROJECT_VERSION_PATCH},0
 PRODUCTVERSION ${PROJECT_VERSION_MAJOR},${PROJECT_VERSION_MINOR},${PROJECT_VERSION_PATCH},0
 FILEFLAGSMASK 0x3fL
 FILEFLAGS 0x0L
 FILEOS VOS_NT_WINDOWS32
 FILETYPE VFT_APP
 FILESUBTYPE 0x0L
BEGIN
    BLOCK \"StringFileInfo\"
    BEGIN
        BLOCK \"040904b0\"
        BEGIN
            VALUE \"CompanyName\", \"Swyfe\"
            VALUE \"FileDescription\", \"KiloSift - File Sorter\"
            VALUE \"FileVersion\", \"${PROJECT_VERSION}.0\"
            VALUE \"InternalName\", \"${PROJECT_NAME}.exe\"
            VALUE \"LegalCopyright\", \"Copyright (c) 2026 Swyfe\"
            VALUE \"OriginalFilename\", \"${PROJECT_NAME}.exe\"
            VALUE \"ProductName\", \"${PROJECT_NAME}\"
            VALUE \"ProductVersion\", \"${PROJECT_VERSION}.0\"
        END
    END
    BLOCK \"VarFileInfo\"
    BEGIN
        VALUE \"Translation\", 0x409, 1200
    END
END
")
  target_sources(${PROJECT_NAME} PRIVATE "${RC_FILE}")
endif()

if(ENABLE_SANITIZERS AND NOT MSVC)
  target_compile_options(KiloSiftCore PRIVATE
    -fsanitize=address,undefined -fno-omit-frame-pointer -g
  )
  target_link_options(KiloSiftCore PRIVATE
    -fsanitize=address,undefined
  )
endif()