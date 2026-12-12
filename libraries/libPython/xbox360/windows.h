/*
 * windows.h shim for Xbox 360
 *
 * Redirects to xtl.h which provides the Windows-like API on Xbox 360.
 * This allows code that includes <windows.h> to compile on Xbox 360.
 */

#ifndef _XBOX360_WINDOWS_H_SHIM
#define _XBOX360_WINDOWS_H_SHIM

#include <xtl.h>

/* Xbox 360 xtl.h should provide most Win32 threading APIs:
 * CreateThread, WaitForSingleObject, CRITICAL_SECTION, etc.
 * Plus HANDLE, DWORD, BOOL, TRUE, FALSE, etc.
 */

/* Ensure NTDDI_VERSION is not set to Vista+ on Xbox 360 */
#ifndef NTDDI_VERSION
#define NTDDI_VERSION 0x05010000  /* XP level */
#endif

/* ====================================================================
 * Missing Win32 constants that Xbox 360 xtl.h doesn't define
 * ==================================================================== */

/* FormatMessage flags (errors.c) */
#ifndef FORMAT_MESSAGE_ALLOCATE_BUFFER
#define FORMAT_MESSAGE_ALLOCATE_BUFFER  0x00000100
#endif
#ifndef FORMAT_MESSAGE_FROM_SYSTEM
#define FORMAT_MESSAGE_FROM_SYSTEM      0x00001000
#endif
#ifndef FORMAT_MESSAGE_IGNORE_INSERTS
#define FORMAT_MESSAGE_IGNORE_INSERTS   0x00000200
#endif

/* File handle flags (fileutils.c) */
#ifndef HANDLE_FLAG_INHERIT
#define HANDLE_FLAG_INHERIT  0x00000001
#endif
#ifndef FILE_TYPE_CHAR
#define FILE_TYPE_CHAR  0x0002
#endif
#ifndef FILE_TYPE_PIPE
#define FILE_TYPE_PIPE  0x0003
#endif

/* Stub FormatMessageW if not available */
#ifndef FormatMessageW
#define FormatMessageW(flags, src, msgId, langId, buf, size, args) (0)
#endif

/* CryptoAPI stubs (random.c) */
#ifndef HCRYPTPROV
typedef unsigned long HCRYPTPROV;
#endif
#ifndef PROV_RSA_FULL
#define PROV_RSA_FULL  1
#endif
#ifndef CRYPT_VERIFYCONTEXT
#define CRYPT_VERIFYCONTEXT  0xF0000000
#endif
#ifndef CryptAcquireContext
#define CryptAcquireContext(a,b,c,d,e)  (FALSE)
#endif
#ifndef CryptGenRandom
#define CryptGenRandom(a,b,c)  (FALSE)
#endif
#ifndef CryptReleaseContext
#define CryptReleaseContext(a,b)  (FALSE)
#endif

/* Version info (sysmodule.c) */
#ifndef OSVERSIONINFOEX
typedef struct _OSVERSIONINFOEXA {
    DWORD dwOSVersionInfoSize;
    DWORD dwMajorVersion;
    DWORD dwMinorVersion;
    DWORD dwBuildNumber;
    DWORD dwPlatformId;
    char szCSDVersion[128];
    WORD wServicePackMajor;
    WORD wServicePackMinor;
    WORD wSuiteMask;
    BYTE wProductType;
    BYTE wReserved;
} OSVERSIONINFOEXA, *POSVERSIONINFOEXA, *LPOSVERSIONINFOEXA;
typedef OSVERSIONINFOEXA OSVERSIONINFOEX;
typedef OSVERSIONINFOEXA *POSVERSIONINFOEX;
typedef OSVERSIONINFOEXA *LPOSVERSIONINFOEX;
#endif
/* Callers pass the EX struct through the base type (it is the same prefix),
   so the base type has to name that same layout for their casts to compile */
#ifndef OSVERSIONINFO
typedef OSVERSIONINFOEXA OSVERSIONINFOA;
typedef OSVERSIONINFOA *LPOSVERSIONINFOA;
typedef OSVERSIONINFOA OSVERSIONINFO;
typedef OSVERSIONINFOA *POSVERSIONINFO;
typedef OSVERSIONINFOA *LPOSVERSIONINFO;
#endif
#ifndef VER_NT_WORKSTATION
#define VER_NT_WORKSTATION  1
#endif
#ifndef VER_PLATFORM_WIN32_NT
#define VER_PLATFORM_WIN32_NT  2
#endif

/* Version info. The Xbox 360 has no GetVersionEx(), and the old stub
   returned FALSE, which made Python raise "OSError: [WinError 0]" from
   three places: PyInit_time() (so "import time" failed, and with it
   "import threading" and every script that uses it), sys.getwindowsversion()
   and the startup code in unicodeobject.c. Fill in a fixed version instead
   that reads as a Windows NT 5.1 workstation: callers only test
   dwMajorVersion >= 6 and report the fields. */
#ifndef GetVersionEx
static BOOL WINAPI xbox360_GetVersionEx(LPOSVERSIONINFOEXA info)
{
    DWORD size;
    if (info == NULL)
        return FALSE;
    size = info->dwOSVersionInfoSize;
    if (size < sizeof(OSVERSIONINFOEXA))
        return FALSE;
    ZeroMemory(info, size);
    info->dwOSVersionInfoSize = size;
    info->dwMajorVersion = 5;
    info->dwMinorVersion = 1;
    info->dwBuildNumber = 2600;
    info->dwPlatformId = VER_PLATFORM_WIN32_NT;
    info->szCSDVersion[0] = '\0';
    info->wServicePackMajor = 3;
    info->wServicePackMinor = 0;
    info->wSuiteMask = 0;
    info->wProductType = VER_NT_WORKSTATION;
    info->wReserved = 0;
    return TRUE;
}
#define GetVersionEx(a)  xbox360_GetVersionEx(a)
#endif

/* Handle inheritance stubs. The Xbox 360 has no child processes, so no
   handle is ever inheritable. Python's fileutils.c raises
   "OSError: [WinError 0]" when either of these reports failure, so they
   have to succeed: GetHandleInformation reports "not inheritable" and
   SetHandleInformation accepts the request and does nothing. */
#ifndef SetHandleInformation
#define SetHandleInformation(h, mask, flags)  (TRUE)
#endif
#ifndef GetHandleInformation
static BOOL WINAPI xbox360_GetHandleInformation(HANDLE h, LPDWORD flags)
{
    if (flags == NULL)
        return FALSE;
    *flags = 0;
    return TRUE;
}
#define GetHandleInformation(h, flags)  xbox360_GetHandleInformation(h, flags)
#endif

/* GetFileType stub */
#ifndef GetFileType
#define GetFileType(h)  (0)
#endif

/* Virtual memory constants (obmalloc.c) */
#ifndef MEM_COMMIT
#define MEM_COMMIT      0x1000
#endif
#ifndef MEM_RESERVE
#define MEM_RESERVE     0x2000
#endif
#ifndef MEM_RELEASE
#define MEM_RELEASE     0x8000
#endif
#ifndef PAGE_READWRITE
#define PAGE_READWRITE  0x04
#endif

/* Code page constants (unicodeobject.c) */
#ifndef CP_UTF7
#define CP_UTF7  65000
#endif
#ifndef CP_UTF8
#define CP_UTF8  65001
#endif
#ifndef MB_ERR_INVALID_CHARS
#define MB_ERR_INVALID_CHARS  0x00000008
#endif
#ifndef WC_NO_BEST_FIT_CHARS
#define WC_NO_BEST_FIT_CHARS  0x00000400
#endif

#endif /* _XBOX360_WINDOWS_H_SHIM */
