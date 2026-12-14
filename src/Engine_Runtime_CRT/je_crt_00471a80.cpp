// Function: je_crt_00471a80
// Address:  0x00471a80 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:12:59.086Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00471a80
/*
 * Notes:
 * Clears and deallocates all heap-allocated entries stored in the global CGlobalPtrArray (g_aGlobalEntries at 0x76c8a4) and resets its backing buffer and counters (Engine_Runtime_CRT.cpp).
 * 
 * Global Layout:
 * - g_aGlobalEntries (0x76c8a4): int m_nCount at +0x00, int m_nAlloc at +0x04 (0x76c8a8), void** m_pData at +0x08 (0x76c8ac).
 * 
 * Algorithm & Side Effects:
 * 1. Iterates i downward from g_aGlobalEntries.m_nCount - 1 to 0.
 * 2. On each iteration, fetches g_aGlobalEntries[i] through the bounds-checked operator[] (logging an assert at line 0x72b of exobase.h if out of bounds), removes slot i via RemoveAt(i), and frees the entry pointer via free().
 * 3. After emptying all elements, if m_pData != NULL, frees the backing pointer array and zeroes both m_pData and m_nAlloc.
 * 4. Resets m_nCount to 0.
 * 
 * Compiler Codegen Notes:
 * - Holding 0 in ebx across the function lets MSVC emit cmp esi,ebx, push ebx, and mov ds:<addr>,ebx without repeating zero immediates.
 */

#include "je_common.h"
#include <stdlib.h>

struct CDebugLog {
    void LogAssert(int nLine, const char* szFile, const char* szMessage);
};

struct CDebugSystem {
    unsigned char m_pad00[0x8];
    CDebugLog* m_pLog;
};

extern CDebugSystem* g_pDebugSystem;

struct CGlobalPtrArray {
    int m_nCount;
    int m_nAlloc;
    void** m_pData;

    void RemoveAt(int nIndex);

    void* operator[](int nIndex) const {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pDebugSystem->m_pLog->LogAssert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL);
        }
        return m_pData[nIndex];
    }
};

extern CGlobalPtrArray g_aGlobalEntries;

void ClearGlobalEntries() {
    for (int i = g_aGlobalEntries.m_nCount - 1; i >= 0; i--) {
        void* pEntry = g_aGlobalEntries[i];
        g_aGlobalEntries.RemoveAt(i);
        free(pEntry);
    }
    if (g_aGlobalEntries.m_pData != NULL) {
        free(g_aGlobalEntries.m_pData);
        g_aGlobalEntries.m_pData = NULL;
        g_aGlobalEntries.m_nAlloc = 0;
    }
    g_aGlobalEntries.m_nCount = 0;
}
