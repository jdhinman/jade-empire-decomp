// Function: je_render_005d5030
// Address:  0x005d5030 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:53:12.325Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d5030
/*
 * Notes:
 * Variadic bounded string formatting utility (`FormatStringSafe`, `__cdecl`) used across the Aurora D3D9 renderer subsystem (called by `0x005A0A30`, `0x005A1250`, `0x005A1340`, `0x005A1390`, `0x005AF6A0`, and `0x005AF970` for shader, texture, and diagnostic string formatting). Unlike raw MSVC `_vsnprintf`, which omits the trailing null byte when output fills or exceeds the buffer, this wrapper explicitly enforces null termination.
 * 
 * Parameters:
 * - `char* pszBuffer` (`[esp+0x4]` at entry): destination character buffer.
 * - `int nBufferSize` (`[esp+0x8]` at entry): signed capacity of `pszBuffer` in bytes.
 * - `const char* pszFormat` (`[esp+0xC]` at entry): printf-style format string.
 * - `...` (`[esp+0x10]` onward): variadic format arguments.
 * 
 * Algorithm and edge cases:
 * 1. Guards against non-positive sizes: if `nBufferSize <= 0`, returns immediately without writing to `pszBuffer`.
 * 2. Initializes `va_list` to the first variadic argument and calls CRT `_vsnprintf(pszBuffer, nBufferSize, pszFormat, pArgs)` (`0x006B47D8`).
 * 3. Unconditionally writes `'\0'` to `pszBuffer[nBufferSize - 1]` so truncated strings are always null-terminated.
 * 4. Discards the `_vsnprintf` return value (`void` return).
 * 
 * Compiler codegen notes:
 * - MSVC .NET 2003 (`/O2`) keeps `nBufferSize` in `esi` across the `_vsnprintf` call and delays saving `edi` (`pszBuffer`) until inside the `nBufferSize > 0` branch, then computes `pszBuffer[nBufferSize - 1]` in a single addressing mode (`mov BYTE PTR [edi+esi*1-0x1], 0x0`).
 */

#include "je_common.h"
#include <stdarg.h>
#include <stdio.h>

void FormatStringSafe(char* pszBuffer, int nBufferSize, const char* pszFormat, ...) {
    if (nBufferSize > 0) {
        va_list pArgs;
        va_start(pArgs, pszFormat);
        _vsnprintf(pszBuffer, nBufferSize, pszFormat, pArgs);
        va_end(pArgs);
        pszBuffer[nBufferSize - 1] = '\0';
    }
}
