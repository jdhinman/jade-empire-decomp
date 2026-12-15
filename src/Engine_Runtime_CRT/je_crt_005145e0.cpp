// Function: je_crt_005145e0
// Address:  0x005145e0 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:17:08.050Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005145e0
/*
 * Notes:
 * Bounds-checked array subscript operator CExoRecordArrayList::operator[] (an instantiation of BioWare's CExoArrayList<T> template for 0x1f0 / 496-byte elements, defined in `../commoninclude\exobase.h` line 1835 / `0x72b`) in Engine_Runtime_CRT.cpp, called from multiple game/UI routines (0x00515140, 0x00541130, 0x005412e0, 0x00541ba0, 0x0054bec0, 0x0058c4e0).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `CExoRecordArrayList*`):
 *   - `+0x00`: `m_nNum` (`int`), current number of active elements.
 *   - `+0x04`: `m_nArraySize` (`int`), allocated capacity.
 *   - `+0x08`: `m_pElements` (`CExoArrayRecord*`), backing contiguous array of 0x1f0-byte (496-byte) elements.
 * - `nIndex` (`int`, stack arg `[esp+4]`, callee-cleaned `ret 0x4`): zero-based element index.
 * - `g_pExoBase` (`0x0076c588`): `+0x08` points to `m_pcExoDebug` (`CExoDebug*`), whose `Assert` (`0x006531f0`) logs/triggers assertion failures.
 * 
 * Algorithm & Side Effects:
 * 1. Validates `0 <= nIndex < m_nNum`. If out of bounds, invokes `g_pExoBase->m_pcExoDebug->Assert(1835, "../commoninclude\\exobase.h", 0)`.
 * 2. Regardless of the assertion (non-fatal in release builds), computes `&m_pElements[nIndex]` and returns the reference in `EAX`.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 `/O2` strength-reduces multiplication by 496 (`0x1f0 = 31 * 16`) into `shl eax, 5; sub eax, esi; shl eax, 4` before adding `m_pElements`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    uint32_t m_nField00;
    uint32_t m_nField04;
    CExoDebug* m_pcExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoArrayRecord {
    unsigned char m_data[0x1f0];
};

class CExoRecordArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    CExoArrayRecord* m_pElements;

    CExoArrayRecord& operator[](int nIndex);
};

CExoArrayRecord& CExoRecordArrayList::operator[](int nIndex) {
    if (nIndex < 0 || nIndex >= m_nNum) {
        g_pExoBase->m_pcExoDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
    }
    return m_pElements[nIndex];
}
