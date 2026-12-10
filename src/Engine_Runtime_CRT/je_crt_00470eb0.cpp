// Function: je_crt_00470eb0
// Address:  0x00470eb0 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:35:48.258Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00470eb0
/*
 * Notes:
 * CPointerArray::ClearTail (VA 0x00470eb0, 100 bytes, Engine_Runtime_CRT.cpp) iteratively deletes and removes heap-allocated pointer entries from the back of a BioWare bounds-checked dynamic pointer array, optionally preserving the first element.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in EDI): `CPointerArray` (`m_nNum` at +0x00, `m_nArraySize` at +0x04, `m_pElements` at +0x08).
 * - `bKeepFirst` (stack +0x04, `ret 0x4`): When non-zero, reduces the iteration bound by 1 so the base element remains intact.
 * - `g_pExoBase->m_pExoDebug` (+0x08): Bounds-check assertion handler (`0x6531f0`).
 * 
 * Algorithm & Side Effects:
 * 1. Computes `nCount = m_nNum - (bKeepFirst ? 1 : 0)` and loops `nCount + 1` iterations (returning immediately if `nCount < 0`).
 * 2. On each iteration, if `m_nNum > 0`, computes `nLast = m_nNum - 1`, validates `0 <= nLast < m_nNum` (calling `CExoDebug::Assert(0x72B, "../commoninclude\\exobase.h", 0)` on failure), frees `m_pElements[nLast]` via `operator delete` (0x6b2306), and removes slot `nLast` via `RemoveAt(nLast)` (0x57ebe0).
 * 
 * Modding & Codegen Notes:
 * MSVC 7.1 transforms `for (int i = nCount; i >= 0; i--)` into a `lea ebx, [eax+1]` down-counter loop and keeps `nLast` in ESI across `operator delete` and `RemoveAt`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CPointerArray {
public:
    int m_nNum;
    int m_nArraySize;
    void** m_pElements;

    void RemoveAt(int nIndex);
    void ClearTail(int bKeepFirst);
};

void CPointerArray::ClearTail(int bKeepFirst) {
    int nCount = m_nNum;
    if (bKeepFirst) {
        nCount--;
    }
    for (int i = nCount; i >= 0; i--) {
        if (m_nNum > 0) {
            int nLast = m_nNum - 1;
            if (nLast < 0 || nLast >= m_nNum) {
                g_pExoBase->m_pExoDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
            }
            operator delete(m_pElements[nLast]);
            RemoveAt(nLast);
        }
    }
}
