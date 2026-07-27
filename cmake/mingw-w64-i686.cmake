set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86)

set(CMAKE_C_COMPILER i686-w64-mingw32-gcc)
set(CMAKE_CXX_COMPILER i686-w64-mingw32-g++)
set(CMAKE_RC_COMPILER i686-w64-mingw32-windres)

set(CMAKE_FIND_ROOT_PATH 
    /usr/i686-w64-mingw32
    /usr/lib/gcc/i686-w64-mingw32/13-win32
)

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

set(CMAKE_CXX_STANDARD_INCLUDE_DIRECTORIES 
    /usr/i686-w64-mingw32/include/c++
    /usr/i686-w64-mingw32/include/c++/i686-w64-mingw32
    /usr/lib/gcc/i686-w64-mingw32/13-win32/include
    /usr/lib/gcc/i686-w64-mingw32/13-win32/include/c++
    /usr/i686-w64-mingw32/include
)

set(CMAKE_C_STANDARD_INCLUDE_DIRECTORIES 
    /usr/i686-w64-mingw32/include
    /usr/lib/gcc/i686-w64-mingw32/13-win32/include
    /usr/lib/gcc/i686-w64-mingw32/13-win32/include-fixed
)