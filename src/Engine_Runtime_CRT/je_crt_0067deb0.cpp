// Function: je_crt_0067deb0
// Address:  0x0067deb0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:42:05.951Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0067deb0
/*
 * Notes:
 * Role & Subsystem:
 * DebugPrintf is a variadic diagnostic logging utility in the runtime/audio library layer (called by audio subsystem helpers such as 0x670fb0, 0x672ef0, and 0x67def0). It formats a printf-style message into a fixed-size 512-byte stack buffer and forwards the formatted string to the Win32 debugger via KERNEL32.dll!OutputDebugStringA.
 * 
 * Parameters & Stack Layout:
 * - szFormat (const char*, [esp+0x4] before frame allocation): printf-style format string.
 * - ... (variadic arguments starting at [esp+0x8] before frame allocation, accessed via lea eax, [esp+0x208] after sub esp, 0x200).
 * - Local stack frame: 0x200 (512) bytes for the formatted output buffer, with no /GS security cookie in the original static-library object file.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes a va_list pointing immediately after szFormat on the caller's stack.
 * 2. Calls _vsnprintf((char*)aBuffer, 0x1ff, szFormat, pArgs) to format up to 511 characters into the 512-byte stack buffer.
 * 3. Passes the buffer pointer to KERNEL32.dll!OutputDebugStringA (invoked indirectly through the IAT slot via __declspec(dllimport)).
 * 4. Releases the 0x200-byte stack frame and returns to the __cdecl caller.
 * Side effects are limited to emitting the formatted string to any attached Win32 debugger.
 * 
 * Edge Cases & Invariants:
 * _vsnprintf is passed count 0x1ff (511), leaving room for a terminating NUL if the formatted output is shorter than 511 bytes; note that if the formatted string reaches or exceeds 511 characters, _vsnprintf does not automatically write a trailing NUL byte, so callers are expected to pass bounded diagnostic messages.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy /GS), declaring the 512-byte buffer as uint32_t aBuffer[128] reproduces the original non-/GS 0x200-byte stack frame without injecting a GS 1.0 character-array security cookie, yielding an exact 15/15 instruction match including mov ecx, [esp+4], sub esp, 0x200, _vsnprintf argument pushes, add esp, 0x10, indirect OutputDebugStringA call, and add esp, 0x200.
 */

#include "je_common.h"
#include <stdarg.h>

extern "C" {
    int _vsnprintf(char* pBuffer, size_t nCount, const char* szFormat, va_list pArgs);
    __declspec(dllimport) void __stdcall OutputDebugStringA(const char* szOutput);
}

void DebugPrintf(const char* szFormat, ...) {
    uint32_t aBuffer[128];
    va_list pArgs;
    va_start(pArgs, szFormat);
    _vsnprintf((char*)aBuffer, 0x1ff, szFormat, pArgs);
    va_end(pArgs);
    OutputDebugStringA((const char*)aBuffer);
}
