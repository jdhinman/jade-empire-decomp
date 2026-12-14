// Function: je_crt_004e0320
// Address:  0x004e0320 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:15:59.099Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e0320
/*
 * Notes:
 * Removes a matching pointer element from an Aurora CExoPtrArray by linear search, asserting both that the pointer was present before removal and that no duplicate remains afterwards (Engine_Runtime_CRT.cpp / exobase.h).
 * 
 * Parameters & Layout:
 * - __thiscall member function taking (void* const& rValue), returning void (ret 0x4).
 * - CExoPtrArray layout: int m_nCount at +0x00, int m_nAlloc at +0x04, void** m_pData at +0x08.
 * 
 * Algorithm & Side Effects:
 * 1. Scans i from 0 to m_nCount - 1 until m_pData[i] == rValue.
 * 2. If i >= m_nCount (not found), logs an assertion failure at line 0x80d of "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h" via g_pDebugSystem->m_pLog->LogAssert.
 * 3. Calls RemoveAt(i) to delete slot i and compact the array.
 * 4. Performs a post-removal verification scan over j in [0, m_nCount): if any remaining element equals rValue, logs an assertion failure at line 0x811 of "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h".
 * 
 * Compiler Codegen Notes:
 * - Passing rValue by const reference reproduces the pointer argument in ebx and the per-iteration dereference cmp edx, DWORD PTR [ebx] in the post-removal verification loop.
 */

#include "je_common.h"

struct CDebugLog {
    void LogAssert(int nLine, const char* szFile, const char* szMessage);
};

struct CDebugSystem {
    unsigned char m_pad00[0x8];
    CDebugLog* m_pLog;
};

extern CDebugSystem* g_pDebugSystem;

class CExoPtrArray {
public:
    int m_nCount;
    int m_nAlloc;
    void** m_pData;

    void RemoveAt(int nIndex);
    void Remove(void* const& rValue);
};

void CExoPtrArray::Remove(void* const& rValue) {
    int i;
    for (i = 0; i < m_nCount; i++) {
        if (m_pData[i] == rValue) {
            break;
        }
    }
    if (i >= m_nCount) {
        g_pDebugSystem->m_pLog->LogAssert(0x80d, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL);
    }
    RemoveAt(i);
    for (int j = 0; j < m_nCount; j++) {
        if (m_pData[j] == rValue) {
            g_pDebugSystem->m_pLog->LogAssert(0x811, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL);
        }
    }
}
