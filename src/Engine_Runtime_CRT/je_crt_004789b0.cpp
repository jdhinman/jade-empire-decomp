// Function: je_crt_004789b0
// Address:  0x004789b0 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:56:03.778Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004789b0
/*
 * Notes:
 * Role & Subsystem:
 * Indexed element accessor (`CExoObjectList::GetElement`) for an Aurora/Odyssey engine list container wrapping a `CExoArrayList<void*>` member in `Engine_Runtime_CRT.cpp`. Used by animation and game-object subsystems to safely fetch a pointer entry by zero-based index while returning `NULL` when the index is at or beyond the active count.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `__thiscall`): pointer to `CExoObjectList`:
 *   - `+0x00`: `m_pVtable` (4 bytes; vtable pointer / base header).
 *   - `+0x04`: `m_aElements.m_nUsed` (`int`, active element count).
 *   - `+0x08`: `m_aElements.m_nAllocated` (`int`, backing array capacity).
 *   - `+0x0C`: `m_aElements.m_pElements` (`void**`, contiguous element pointer array).
 * - `nIndex` (`[esp+0x4]`, `int`): requested zero-based element index (callee-cleaned `ret 0x4`).
 * 
 * Algorithm & Side Effects:
 * First checks `nIndex < m_aElements.m_nUsed`; if false, immediately returns `NULL` (`xor eax, eax`). Otherwise delegates to `CExoArrayList<void*>::operator[](nIndex)`, which validates `0 <= nIndex < m_nUsed` and invokes `g_pExoBase->m_pcExoDebug->Assert(1835, "../commoninclude\\exobase.h", 0)` on negative or out-of-range indices before returning `m_pElements[nIndex]`.
 * 
 * Edge Cases & Codegen Notes:
 * Negative indices pass the initial signed `< m_nUsed` check (when `m_nUsed >= 0`) and trigger the debug assertion before indexing `m_pElements[nIndex]`. Under MSVC 7.1 `/O2 /Ob2`, `operator[]` is inlined and the redundant `nIndex < m_nUsed` comparison is preserved across the `test esi, esi; jl` guard, matching all 25 instructions verbatim.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    uint32_t m_nReserved0;
    uint32_t m_nReserved4;
    CExoDebug* m_pcExoDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nUsed;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nUsed) {
            g_pExoBase->m_pcExoDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CExoObjectList {
    void* m_pVtable;
    CExoArrayList<void*> m_aElements;

    void* GetElement(int nIndex);
};

void* CExoObjectList::GetElement(int nIndex) {
    if (nIndex < m_aElements.m_nUsed) {
        return m_aElements[nIndex];
    }
    return 0;
}
