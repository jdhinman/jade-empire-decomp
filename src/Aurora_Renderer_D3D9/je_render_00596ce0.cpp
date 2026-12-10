// Function: je_render_00596ce0
// Address:  0x00596ce0 (281 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:05:06.675Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00596ce0
/*
 * Notes:
 * LogD3DError formats a `printf`-style diagnostic message into a 512-byte stack buffer, appends it to `logs\d3d.log` (writing a session banner header on the first log call), and mirrors the message to the Win32 debugger via `OutputDebugStringA`.
 * 
 * Parameters and static state:
 * - `sFormat` (`const char*`, `[esp+0x4]`): `printf`-style format string followed by variadic arguments (`...`).
 * - `g_szD3DLogMode` (`static char[2]`, `0x75d054`): initialized to `"w"` so the first write truncates the previous session's log file; mutated in place to `'a'` after emitting the banner so subsequent calls append.
 * 
 * Algorithm and side effects:
 * 1. Formats the variadic arguments into `char szBuffer[512]` using `_vsnprintf(szBuffer, 512, sFormat, args)` (`0x6b47d8`). Note that `_vsnprintf` does not guarantee null-termination if the formatted string reaches 512 characters.
 * 2. Opens `"logs\\d3d.log"` via `fopen` (`0x6b2b00`) using `g_szD3DLogMode`.
 * 3. If `pFile != 0`:
 *    - On the first open (`g_szD3DLogMode[0] == 'w'`), calls `GetLocalTime(&st)`, switches `g_szD3DLogMode[0]` to `'a'`, and prints a 5-line banner via `fprintf` (`0x6b2aa4`) including the build date/time (`"Jan 23 2007"`, `"12:55:19"`) and local timestamp (`MM/DD/YYYY HH:MM`).
 *    - Writes `szBuffer` via `fwrite(szBuffer, strlen(szBuffer), 1, pFile)` (`0x6b2b13`), flushes via `fflush` (`0x6b4727`), and closes via `fclose` (`0x6b2a4e`).
 * 4. Always outputs `szBuffer` via `OutputDebugStringA`.
 * 
 * Compiler codegen notes:
 * - Declaring `char szBuffer[512]` triggers MSVC 7.1 `/GS` stack cookie protection (`sub esp, 0x214` = `SYSTEMTIME` 16 B + `szBuffer` 512 B + cookie 4 B) checked via `__security_check_cookie` (`0x6b2a40`).
 * - Under `/O2 /Oi`, `strlen(szBuffer)` is inlined directly before `fwrite`, and stack cleanup across the five `fprintf` calls is coalesced into a single `add esp, 0x44`.
 */

#include <stdarg.h>

typedef unsigned short WORD;
typedef unsigned int size_t;

struct SYSTEMTIME {
    WORD wYear;
    WORD wMonth;
    WORD wDayOfWeek;
    WORD wDay;
    WORD wHour;
    WORD wMinute;
    WORD wSecond;
    WORD wMilliseconds;
};

struct FILE;

extern "C" {
    __declspec(dllimport) void __stdcall GetLocalTime(SYSTEMTIME* lpSystemTime);
    __declspec(dllimport) void __stdcall OutputDebugStringA(const char* lpOutputString);

    int __cdecl _vsnprintf(char* buffer, size_t count, const char* format, va_list argptr);
    FILE* __cdecl fopen(const char* filename, const char* mode);
    int __cdecl fprintf(FILE* stream, const char* format, ...);
    size_t __cdecl fwrite(const void* buffer, size_t size, size_t count, FILE* stream);
    int __cdecl fflush(FILE* stream);
    int __cdecl fclose(FILE* stream);
    size_t __cdecl strlen(const char* str);
}

static char g_szD3DLogMode[2] = "w";

void __cdecl LogD3DError(const char* sFormat, ...) {
    char szBuffer[512];
    va_list args;
    va_start(args, sFormat);
    _vsnprintf(szBuffer, 512, sFormat, args);
    va_end(args);

    FILE* pFile = fopen("logs\\d3d.log", g_szD3DLogMode);
    if (pFile) {
        if (g_szD3DLogMode[0] == 'w') {
            SYSTEMTIME st;
            GetLocalTime(&st);
            g_szD3DLogMode[0] = 'a';
            fprintf(pFile, "================================================\n");
            fprintf(pFile, "D3D Error Log - Jade Empire\n");
            fprintf(pFile, "Compile Time: %s %s\n", __DATE__, __TIME__);
            fprintf(pFile, "Run Time: %02u/%02u/%04u %02i:%02i\n", st.wMonth, st.wDay, st.wYear, st.wHour, st.wMinute);
            fprintf(pFile, "================================================\n");
        }
        fwrite(szBuffer, strlen(szBuffer), 1, pFile);
        fflush(pFile);
        fclose(pFile);
    }

    OutputDebugStringA(szBuffer);
}
