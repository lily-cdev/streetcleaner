cmake_minimum_required(VERSION 3.16)
project(streetcleaner)

set(CMAKE_C_STANDARD 23)
set(CMAKE_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)

if(Release)
	set(CMAKE_TOOLCHAIN_FILE ${ANDROID_NDK}/build/cmake/android.toolchain.cmake)
	set(ANDROID_PLATFORM android-21)
	set(ANDROID_ABI arm64-v8a)
endif()

add_subdirectory(raylib)

include_directories(streetcleaner PRIVATE
	./raylib/src
	./internal/include
	./internal/core
)

add_executable(streetcleaner
	internal/core/main.c
	internal/source/rifle.c
	internal/source/enemies.c
	internal/source/rendering.c
	internal/source/titles.c
	internal/source/fonts.c
	internal/source/strike.c
	internal/source/shake.c
	internal/source/damage.c
)

if (Release)
	target_link_libraries(streetcleaner PRIVATE raylib -lm android log)
else()
	target_link_libraries(streetcleaner PRIVATE raylib -lm)
endif()