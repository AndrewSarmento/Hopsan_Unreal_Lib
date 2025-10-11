@echo off
set PATH=C:/Program Files/Hopsan/mingw64/bin;%PATH%
@echo on
if exist Unreal_Lib.dll (
  del Unreal_Lib.dll
)
g++ -I"C:/Program Files/Hopsan/HopsanCore/include" -std=c++14 -fPIC -w -Wl,--rpath,"C:/Users/andgo53/Documents/Hopsan-development-libraries-main/Unreal_Lib/Unreal_Lib" -DHOPSAN_BUILD_TYPE_RELEASE -DHOPSANCORE_DLLIMPORT  Unreal_Lib.cpp -L"C:/Program Files/Hopsan/bin" -L"C:/Program Files/Hopsan/lib" -lhopsancore -lws2_32  -D_USE_MATH_DEFINES=""  -shared -o Unreal_Lib.dll
