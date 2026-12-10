// Function: je_crt_004519d0
// Address:  0x004519d0 (119 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:25:49.697Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004519d0
/*
 * Notes:
 * Removes the element at `nIndex` from a 64-byte-element `CExoArrayList` by shifting all subsequent elements down by one slot (`CExoArrayList64::DelIndex`, `0x004519d0`).
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CExoArrayList64*`): Dynamic array container (`int m_nNum` at `+0x00`, `int m_nArraySize` at `+0x04`, `CArrayElement64* m_pElements` at `+0x08`), where each element is 64 bytes (`16 * uint32_t`).
 * - `nIndex` (`int`, `ret 0x4`): Zero-based element index to remove.
 * - `g_pExoDebug`: Global debug singleton (`+0x08` = `CExoDebugInternal*`) for assertion logging.
 * 
 * Algorithm & Codegen Notes:
 * 1. Checks `nIndex < 0 || nIndex >= m_nNum` and fires `Assert(2030, "../commoninclude\\exobase.h", 0)` on out-of-bounds access.
 * 2. Decrements `m_nNum` and loops `i = nIndex .. m_nNum - 1`, copying `m_pElements[i + 1]` into `m_pElements[i]` (MSVC emits `rep movsd` with `ecx = 16` for 64-byte struct assignment).
 * 3. Verifies `m_nNum >= 0` after the shift, firing `Assert(2037, "../commoninclude\\exobase.h", 0)` if negative.
 */

#include "je_common.h"

class CExoDebugInternal {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoDebug {
public:
    unsigned char m_pad00[0x8];
    CExoDebugInternal* m_pInternal;
};

extern CExoDebug* g_pExoDebug;

struct CArrayElement64 {
    unsigned int m_nData[16];
};

class CExoArrayList64 {
public:
    int m_nNum;
    int m_nArraySize;
    CArrayElement64* m_pElements;

    void DelIndex(int nIndex);
};

void CExoArrayList64::DelIndex(int nIndex) {
    if (nIndex < 0 || nIndex >= m_nNum) {
        g_pExoDebug->m_pInternal->Assert(2030, "../commoninclude\\exobase.h", 0);
    }
    m_nNum--;
    for (; nIndex < m_nNum; ++nIndex) {
        m_pElements[nIndex] = m_pElements[nIndex + 1];
    }
    if (m_nNum < 0) {
        g_pExoDebug->m_pInternal->Assert(2037, "../commoninclude\\exobase.h", 0);
    }
}
