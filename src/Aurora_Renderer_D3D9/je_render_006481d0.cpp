// Function: je_render_006481d0
// Address:  0x006481d0 (125 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:45:26.521Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006481d0
/*
 * Notes:
 * Removes a substring of nCount characters starting at index nPos from a heap-allocated null-terminated string buffer in CManagedString::DeleteRange by reallocating and copying the surrounding prefix and suffix via strncpy.
 * 
 * Parameters & Struct Layout:
 * - this (CManagedString* in ECX): char* m_szBuffer at offset +0x4.
 * - nPos (int): starting character offset of the range to remove.
 * - nCount (int): number of characters to remove.
 * 
 * Algorithm & Side Effects:
 * - Saves the old buffer pointer pOld = m_szBuffer and measures its length nLen = strlen(pOld).
 * - Allocates a new char buffer of size (nLen - nCount + 1) via operator new and null-terminates index (nLen - nCount).
 * - Copies the prefix [0, nPos) with strncpy(m_szBuffer, pOld, nPos) and the suffix [nPos + nCount, nLen) with strncpy(m_szBuffer + nPos, pOld + nPos + nCount, nLen - nPos - nCount).
 * - Frees pOld via delete[] if non-null.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /Oi /G7) inlines strlen as a byte-scan loop (add esi, 1), emits direct calls to CRT strncpy (non-intrinsic), defers cdecl stack cleanup across operator new and both strncpy calls (add esp, 0x1c), and guards operator delete[] with a null check.
 */

#include "je_common.h"
#include <string.h>

class CManagedString {
public:
    unsigned char m_pad00[0x4];
    char* m_szBuffer;

    void DeleteRange(int nPos, int nCount);
};

void CManagedString::DeleteRange(int nPos, int nCount) {
    char* pOld = m_szBuffer;
    int nLen = (int)strlen(pOld);
    m_szBuffer = new char[nLen - nCount + 1];
    m_szBuffer[nLen - nCount] = '\0';
    strncpy(m_szBuffer, pOld, nPos);
    strncpy(m_szBuffer + nPos, pOld + nPos + nCount, nLen - nPos - nCount);
    if (pOld != NULL) {
        delete[] pOld;
    }
}
