// Function: je_crt_00653c30
// Address:  0x00653c30 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:11:36.563Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653c30
/*
 * Notes:
 * Bounds-checked character indexing operator `CExoString::operator[](int nPosition) const` in the Aurora/Odyssey engine string runtime (`Engine_Runtime_CRT.cpp`).
 * 
 * Parameters and object layout:
 * - `this` (`ECX`): pointer to a `CExoString` instance, where offset `+0x00` holds `char* m_sString` (heap-allocated NUL-terminated string buffer, or `NULL` for an empty/uninitialized string) and offset `+0x04` holds `unsigned int m_nBufferLength` (allocated buffer capacity, unused by this accessor).
 * - `nPosition` (`[esp+0x4]` on entry, callee-cleaned via `ret 0x4`): zero-based signed character index.
 * 
 * Algorithm and invariants:
 * 1. Rejects negative indices (`nPosition < 0`) immediately via `test edi, edi; jl`, returning `'\0'`.
 * 2. Loads `m_sString` from `[ecx]` and rejects `NULL` pointers (`test edx, edx; je`), returning `'\0'`.
 * 3. Computes the active string length using `strlen(m_sString)` (rather than trusting `m_nBufferLength`, since buffer capacity may exceed the NUL-terminated string length) and verifies `strlen(m_sString) > (size_t)nPosition`.
 * 4. Returns `m_sString[nPosition]` in `AL` when in bounds, or `'\0'` (`xor al, al`) on any out-of-range or null-buffer access.
 * 
 * Compiler codegen notes:
 * Compiled under MSVC .NET 2003 (`/O2 /Oi /Oy /G7`), the intrinsic `strlen` expands to a Pentium 4-tuned byte scan loop (`lea esi, [eax+1]`, `mov cl, [eax]`, `add eax, 1`, `test cl, cl`, `jne`, `sub eax, esi`). Placing `strlen(m_sString)` on the left-hand side of the unsigned comparison (`strlen(m_sString) > (size_t)nPosition`) directly produces `cmp eax, edi` followed by `jbe` to the shared `xor al, al` fallback epilogue.
 */

#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    char operator[](int nPosition) const;
};

char CExoString::operator[](int nPosition) const {
    if (nPosition >= 0 && m_sString != 0 && strlen(m_sString) > (size_t)nPosition) {
        return m_sString[nPosition];
    }
    return '\0';
}
