// Function: je_crt_005387c0
// Address:  0x005387c0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:47:49.901Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005387c0
/*
 * Notes:
 * CExoArrayList36::operator[] (55 bytes, __thiscall, 1 stack parameter, ret 0x4) is the checked subscript operator for a `CExoArrayList<T>` template instantiation with 36-byte (0x24) elements, instantiated from BioWare's `../commoninclude\exobase.h` (line 1835 / 0x72B).
 * 
 * Parameters and struct layout:
 * - `this` (ECX): `CExoArrayList36*` with `m_nNum` (`int32_t`, active element count) at +0x00, `m_nAllocated` (`int32_t`) at +0x04, and `m_pElements` (`SExoArrayEntry36*`) at +0x08.
 * - `nIndex` ([esp+0x4]): signed 32-bit zero-based element index.
 * - `g_pExoBase`: global pointer to `CExoBase` with `CExoDebug* m_pExoDebug` at +0x08.
 * 
 * Algorithm and side effects:
 * 1. Bounds-checks `nIndex < 0 || nIndex >= m_nNum`.
 * 2. On out-of-bounds access, calls `g_pExoBase->m_pExoDebug->Assert(1835, "../commoninclude\\exobase.h", NULL)` (Aurora `EXOASSERT`).
 * 3. Returns `&m_pElements[nIndex]` (`m_pElements + nIndex * 36`) in EAX.
 * 
 * Edge cases and codegen notes:
 * - `Assert` returns normally in release builds, so indexing still proceeds after a bounds violation.
 * - Under MSVC 7.1 `/O2`, `nIndex` and `this` are saved in ESI and EDI across the conditional `Assert` call, and the 36-byte stride is emitted as `lea ecx, [esi+esi*8]; lea eax, [edx+ecx*4]`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLineNumber, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct SExoArrayEntry36 {
    uint8_t m_data[36];
};

class CExoArrayList36 {
public:
    int32_t m_nNum;
    int32_t m_nAllocated;
    SExoArrayEntry36* m_pElements;

    SExoArrayEntry36& operator[](int32_t nIndex);
};

SExoArrayEntry36& CExoArrayList36::operator[](int32_t nIndex) {
    if (nIndex < 0 || nIndex >= m_nNum) {
        g_pExoBase->m_pExoDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
    }
    return m_pElements[nIndex];
}
