#!/bin/sh
PATH=/usr/bin/:${PATH}
rm -f  libUnreal_Lib.so
g++ -I"/opt/hopsan/HopsanCore/include" -std=c++14 -fPIC -w -Wl,--rpath,"/home/gabriel/Documents/GitHub/Hopsan_Unreal_Lib/Unreal_Lib" -DHOPSAN_BUILD_TYPE_RELEASE  Unreal_Lib.cpp -L"/opt/hopsan/bin" -L"/opt/hopsan/lib" -lhopsancore  -D_USE_MATH_DEFINES="" -D_USE_MATH_DEFINES=""  -shared -o libUnreal_Lib.so
