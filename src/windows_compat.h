#ifndef WINDOWS_COMPAT_H
#define WINDOWS_COMPAT_H

#ifdef _WIN32
    #include <windows.h>
    #include <psapi.h>
#else
    #define WINAPI
    #define VOID void
    typedef void* HANDLE;
    typedef unsigned long DWORD;
    typedef int BOOL;
    #define TRUE 1
    #define FALSE 0
    #define INFINITE 0xFFFFFFFF
    
    #define __declspec(x)
    #define _stdcall
    #define CALLBACK
    
    typedef unsigned char BYTE;
    typedef unsigned short WORD;
    typedef unsigned long ULONG;
    typedef unsigned long long ULONGLONG;
    typedef unsigned long long DWORD64;
    typedef unsigned int UINT;
    typedef unsigned long ULONG_PTR;
    
    typedef struct _SYSTEMTIME {
        WORD wYear;
        WORD wMonth;
        WORD wDayOfWeek;
        WORD wDay;
        WORD wHour;
        WORD wMinute;
        WORD wSecond;
        WORD wMilliseconds;
    } SYSTEMTIME;
    
    typedef struct _MODULEINFO {
        void* lpBaseOfDll;
        DWORD SizeOfImage;
        void* EntryPoint;
    } MODULEINFO;
    
    #define GetModuleInformation(a, b, c, d) (0)
    #define MAX_PATH 260
    #define PROCESS_QUERY_INFORMATION 0x0400
    #define PROCESS_VM_READ 0x0010
    #define GetCurrentProcess() ((HANDLE)-1)
#endif

#endif