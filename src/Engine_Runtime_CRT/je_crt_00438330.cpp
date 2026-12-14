// Function: je_crt_00438330
// Address:  0x00438330 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:22:25.909Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00438330
/*
 * Notes:
 * Role & Subsystem:
 * CExoArrayListInt::operator[] (VA 0x00438330, 52 bytes, Engine_Runtime_CRT.cpp / template instantiation from `exobase.h`) is the bounds-checked indexed element accessor for BioWare's dynamic array container (`CExoArrayList<T>` for 4-byte element types such as `int` or pointers).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): Pointer to the `CExoArrayList` container:
 *   - `+0x00`: `int m_nNumElements` (active element count).
 *   - `+0x04`: `int m_nArraySize` (allocated capacity).
 *   - `+0x08`: `int* m_pElements` (backing contiguous buffer of 4-byte elements).
 * - `nIndex` ([esp+4]): Signed zero-based element index.
 * - `g_pExoBase` (VA 0x0076C588): Global `CExoBase*`; offset `+0x08` holds `CExoDebug* m_pExoDebug`.
 * - Returns `int&` (EAX): Address of `m_pElements[nIndex]`.
 * 
 * Algorithm & Edge Cases:
 * Validates `0 <= nIndex && nIndex < m_nNumElements`. If out of bounds (`nIndex < 0` or `nIndex >= m_nNumElements`), it fires `g_pExoBase->m_pExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)` (line `0x72B`, VA 0x006531F0) and then still returns `&m_pElements[nIndex]` without clamping.
 * 
 * Compiler Codegen:
 * Under MSVC .NET 2003 `/O2`, `esi` and `edi` preserve `this` and `nIndex` across the conditional `Assert` call. The short-circuit `nIndex < 0 || nIndex >= m_nNumElements` lowers to `test edi, edi; jl assert; cmp edi, [esi]; jl ok`, followed by `mov ecx, [esi+8]; lea eax, [ecx+edi*4]; pop edi; pop esi; ret 4`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoArrayListInt {
public:
    int m_nNumElements;
    int m_nArraySize;
    int* m_pElements;

    int& operator[](int nIndex);
};

int& CExoArrayListInt::operator[](int nIndex) {
    if (nIndex < 0 || nIndex >= m_nNumElements) {
        g_pExoBase->m_pExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    return m_pElements[nIndex];
}
