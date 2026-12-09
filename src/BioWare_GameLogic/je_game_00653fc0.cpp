// Function: je_game_00653fc0
// Address:  0x00653fc0 (169 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:41:51.066Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00653fc0
/*
 * Notes:
 * Formats a printf-style variadic string into a `CExoString` (`CExoString::Format`), dynamically growing a temporary scratch buffer in 256-byte increments until `_vsnprintf` succeeds, and then resizing the destination buffer only if necessary.
 * 
 * Parameters and layout:
 * - `pStr` (`this`, `[esp+0x4]` under `__cdecl` variadic calling convention): pointer to `CExoString` with `char* m_sString` at `+0x00` and `unsigned int m_nBufferLength` at `+0x04`.
 * - `sFormat` (`[esp+0x8]`): `const char*` printf format string, followed by variadic arguments starting at `[esp+0x0c]`.
 * 
 * Algorithm and side effects:
 * - Loops starting from `pTemp = 0`, `nBufSize = 0`: frees any previous `pTemp` via `delete[]` (0x006b2306), increments `nBufSize += 0x100`, allocates `new char[nBufSize]` (0x006b27aa), and calls `_vsnprintf(pTemp, nBufSize - 1, sFormat, args)` (0x006b47d8) while the return value `nWritten < 0`.
 * - If `pStr->m_sString` is non-null and `(unsigned int)(nWritten + 1) > pStr->m_nBufferLength`, deletes the existing buffer and clears `m_nBufferLength` and `m_sString` to zero.
 * - If `pStr->m_sString` is null (either originally or after freeing above), sets `m_nBufferLength = nWritten + 1` and allocates `new char[m_nBufferLength]`.
 * - Copies `nWritten` bytes via inline `memcpy`, writes the terminating NUL at `pStr->m_sString[nWritten]`, and deletes `pTemp` if non-null.
 * 
 * Compiler codegen notes:
 * - Merging the reallocation into a single `if (!pStr->m_sString)` block avoids spilling `nWritten` to the stack, keeping `pTemp`, `nBufSize`, `nWritten`, and `pStr` cleanly in `ebx`/`esi`/`ebp`/`edi` with zero local frame.
 */

#include <stdarg.h>

extern "C" int _vsnprintf(char* buffer, unsigned int count, const char* format, va_list argptr);
extern "C" void* memcpy(void* dst, const void* src, unsigned int n);

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
};

void FormatExoString(CExoString* pStr, const char* sFormat, ...) {
    va_list args;
    va_start(args, sFormat);

    char* pTemp = 0;
    int nBufSize = 0;
    int nWritten;
    do {
        if (pTemp) {
            delete[] pTemp;
        }
        nBufSize += 0x100;
        pTemp = new char[nBufSize];
        nWritten = _vsnprintf(pTemp, nBufSize - 1, sFormat, args);
    } while (nWritten < 0);

    if (pStr->m_sString) {
        if ((unsigned int)(nWritten + 1) > pStr->m_nBufferLength) {
            delete[] pStr->m_sString;
            pStr->m_nBufferLength = 0;
            pStr->m_sString = 0;
        }
    }
    if (!pStr->m_sString) {
        pStr->m_nBufferLength = nWritten + 1;
        pStr->m_sString = new char[pStr->m_nBufferLength];
    }

    memcpy(pStr->m_sString, pTemp, nWritten);
    pStr->m_sString[nWritten] = '\0';
    if (pTemp) {
        delete[] pTemp;
    }
}
