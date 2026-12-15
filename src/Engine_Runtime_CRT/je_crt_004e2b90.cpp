// Function: je_crt_004e2b90
// Address:  0x004e2b90 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:59:07.308Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e2b90
/*
 * Notes:
 * CExoListOwner::GetElement (0x004e2b90, 65 bytes, Engine_Runtime_CRT.cpp) performs a bounds-checked lookup into an embedded CExoArrayList<void*> member and returns the element pointer or NULL if the index is out of range.
 * 
 * Signature & ABI:
 * - __thiscall member function (this in ECX, 1 stack arg `int32_t nIndex` at [esp+0x8] after `push esi`, callee cleans 4 bytes via `ret 0x4`), returning a pointer in EAX.
 * 
 * Key struct offsets:
 * - this+0x38 (m_aElements.m_nNum): 32-bit signed element count of the embedded CExoArrayList.
 * - this+0x3C (m_aElements.m_nArraySize): 32-bit allocated capacity of the array list.
 * - this+0x40 (m_aElements.m_pElement): pointer to the heap-allocated array of 4-byte element pointers.
 * - g_pExoBase (0x0076c588)+0x08 (m_pExoDebug): CExoDebug* used for runtime assertions.
 * 
 * Algorithm & edge cases:
 * 1. Checks `m_aElements.m_nNum <= nIndex` and then `nIndex < 0` as two separate early-return guards, returning NULL (0) if either fails.
 * 2. Indexes into `m_aElements[nIndex]`, whose inlined CExoArrayList::operator[] re-checks `nIndex >= m_nNum` and invokes `g_pExoBase->m_pExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL)` before reading `m_pElement[nIndex]`.
 * 
 * Codegen: MSVC 7.1 (/O2 /Oy) preserves `nIndex` in ESI and `this` in EDI across the inlined Assert call; splitting the two bounds checks emits an inline early-return epilogue (`pop edi; xor eax,eax; pop esi; ret 0x4`) before the operator[] body.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLineNumber, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArrayList {
public:
    int32_t m_nNum;
    int32_t m_nArraySize;
    T* m_pElement;

    T& operator[](int32_t nIndex) {
        if (nIndex >= m_nNum) {
            g_pExoBase->m_pExoDebug->Assert(
                0x72B,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0);
        }
        return m_pElement[nIndex];
    }
};

class CExoListOwner {
public:
    uint8_t m_pad00[0x38];
    CExoArrayList<void*> m_aElements;

    void* GetElement(int32_t nIndex);
};

void* CExoListOwner::GetElement(int32_t nIndex) {
    if (m_aElements.m_nNum <= nIndex) {
        return 0;
    }
    if (nIndex < 0) {
        return 0;
    }
    return m_aElements[nIndex];
}
