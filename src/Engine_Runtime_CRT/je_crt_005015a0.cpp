// Function: je_crt_005015a0
// Address:  0x005015a0 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:16:25.600Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005015a0
/*
 * Notes:
 * Removes a matching 32-bit handle element from an Aurora CExoHandleArray by linear search, asserting both that the handle was present before removal and that no duplicate remains afterwards (Engine_Runtime_CRT.cpp / exobase.h).
 * 
 * Parameters & Layout:
 * - __thiscall member function taking (const uint32_t& rHandle), returning void (ret 0x4).
 * - CExoHandleArray layout: int m_nCount at +0x00, int m_nAlloc at +0x04, uint32_t* m_pData at +0x08.
 * 
 * Algorithm & Side Effects:
 * 1. Scans i from 0 to m_nCount - 1 until m_pData[i] == rHandle.
 * 2. If i >= m_nCount (not found), logs an assertion failure at line 0x80d of "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h" via g_pDebugSystem->m_pLog->LogAssert.
 * 3. Calls RemoveAt(i) (0x57ebe0) to delete slot i and compact the array.
 * 4. Performs a post-removal verification scan over j in [0, m_nCount): if any remaining element equals rHandle, logs an assertion failure at line 0x811 of "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h".
 * 
 * Compiler Codegen Notes:
 * - Passing rHandle by const reference reproduces the pointer argument in ebx and the per-iteration dereference cmp edx, DWORD PTR [ebx] in the verification loop.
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

class CExoHandleArray {
public:
    int m_nCount;
    int m_nAlloc;
    uint32_t* m_pData;

    void RemoveAt(int nIndex);
    void Remove(const uint32_t& rHandle);
};

void CExoHandleArray::Remove(const uint32_t& rHandle) {
    int i;
    for (i = 0; i < m_nCount; i++) {
        if (m_pData[i] == rHandle) {
            break;
        }
    }
    if (i >= m_nCount) {
        g_pDebugSystem->m_pLog->LogAssert(0x80d, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL);
    }
    RemoveAt(i);
    for (int j = 0; j < m_nCount; j++) {
        if (m_pData[j] == rHandle) {
            g_pDebugSystem->m_pLog->LogAssert(0x811, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL);
        }
    }
}
