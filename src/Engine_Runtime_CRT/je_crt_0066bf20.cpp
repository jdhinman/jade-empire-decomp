// Function: je_crt_0066bf20
// Address:  0x0066bf20 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:57:56.615Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066bf20
/*
 * Notes:
 * Role and Subsystem:
 * Slot-clearing helper method `CExoSlotTable::ClearSlot` in the BioWare Aurora core runtime (`Engine_Runtime_CRT.cpp`, using `CExoArrayList::operator[]` from `..\commoninclude\exobase.h`). It clears a 32-bit pointer/handle slot in an embedded `CExoArrayList` member when given a valid non-sentinel index.
 * 
 * Parameters and Data Layout:
 * - `this` (`CExoSlotTable*`, passed in ECX via `__thiscall`):
 *   - `+0x344`: `CExoArrayList<void*> m_aSlots`
 *     - `+0x344` (`+0x00` of list): `int32_t m_nCount` (current active element count)
 *     - `+0x348` (`+0x04` of list): `int32_t m_nCapacity` (allocated capacity)
 *     - `+0x34C` (`+0x08` of list): `void** m_pElements` (heap array of 32-bit slot entries)
 * - `nIndex` (`int32_t`, stack arg 1 at `[esp+0x4]`): Slot index to clear, with `-1` (`0xFFFFFFFF`) acting as an invalid-index sentinel.
 * - Global state: `g_pExoBase` (`CExoBase*`) with `m_pExoDebug` at `+0x08`, used to invoke `CExoDebug::Assert(0x72b, "..\\commoninclude\\exobase.h", 0)` on out-of-bounds access.
 * 
 * Algorithm and Edge Cases:
 * If `nIndex == -1` or `m_aSlots.m_nCount <= nIndex`, returns without modifying memory. Otherwise indexes `m_aSlots[nIndex]` through `CExoArrayList::operator[]`—which retains its inlined bounds check (`nIndex < 0 || nIndex >= m_nCount`, firing the `exobase.h` line 1835 assertion if a negative index other than `-1` is passed)—and assigns `0` to `m_pElements[nIndex]`.
 * 
 * Compiler Codegen Notes:
 * Compiled with MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy`) as a `__thiscall` method (`ret 0x4`). Writing the guard as `m_aSlots.m_nCount > nIndex` produces `cmp DWORD PTR [edi+0x344], esi; jle`, while the inlined `operator[]` check (`nIndex < 0 || nIndex >= m_nCount`) emits `test esi, esi; jl; cmp esi, DWORD PTR [edi+0x344]; jl` before storing `0` at `[ecx+esi*4]`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    uint8_t m_pad00[8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int32_t m_nCount;
    int32_t m_nCapacity;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "..\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CExoSlotTable {
public:
    void ClearSlot(int32_t nIndex);

    uint8_t m_pad00[0x344];
    CExoArrayList<void*> m_aSlots;
};

void CExoSlotTable::ClearSlot(int32_t nIndex) {
    if (nIndex != -1 && m_aSlots.m_nCount > nIndex) {
        m_aSlots[nIndex] = 0;
    }
}
