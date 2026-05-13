#!/bin/bash
rm -rf build_android
mkdir build_android
cd build_android
cp -r ../raymob ../build_android/
cp ../internal/core/*.* ./raymob/app/src/main/cpp/
cp ../internal/source/*.* ./raymob/app/src/main/cpp/
cp ../internal/include/*.* ./raymob/app/src/main/cpp/
cp ../external/*.* ./raymob/app/src/main/assets/
cd raymob
chmod +x ./gradlew
./gradlew
./gradlew clean AssembleDebug
cp app/build/outputs/apk/debug/app-debug.apk ..