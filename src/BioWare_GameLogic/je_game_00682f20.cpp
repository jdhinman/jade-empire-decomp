// Function: je_game_00682f20
// Address:  0x00682f20 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:47:54.993Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00682f20
/*
 * Notes:
 * CExoArrayListPair::Add(const CArrayPairEntry& entry) (0x00682f20, 63 B) appends an 8-byte POD element to a dynamic `CExoArrayList<T>` container, growing the backing buffer geometrically when full.
 * 
 * Parameters & Key Struct Offsets (`CExoArrayList<T>`, `this` in ECX via `__thiscall`, 1 stack arg `ret 0x4`):
 * - `entry` (`[esp+0xc]` after `push esi; push edi`): Pointer/const-reference to an 8-byte element (`sizeof(T) == 8`, two 32-bit fields).
 * - `+0x00` (`T* m_pElement`): Heap-allocated contiguous element array.
 * - `+0x04` (`int32_t m_nNum`): Current count of active elements.
 * - `+0x08` (`int32_t m_nArraySize`): Current allocated element capacity.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `m_nNum` against `m_nArraySize`.
 * 2. If `m_nNum == m_nArraySize`, computes the new capacity as `m_nArraySize * 2` when `m_nArraySize != 0`, or an initial capacity of `8` when empty, and calls `Allocate(int32_t)` (0x6824d0) to grow and copy the backing storage.
 * 3. Copies both 32-bit words of `entry` into `m_pElement[m_nNum]` (`[edx + ecx*8]` and `[edx + ecx*8 + 4]`).
 * 4. Increments `m_nNum` by 1.
 * 
 * Compiler Codegen:
 * - Compiled with MSVC 7.1 `/O2 /G7`: P4 tuning emits `add eax, eax` for doubling and `add DWORD PTR [esi+0x4], 0x1` instead of `inc`.
 * - Preserves `esi` (`this`) and `edi` (used for the first 32-bit word copy) across the growth call, matching all 25 instructions with 0 stack delta.
 */

#include "je_common.h"

struct CArrayPairEntry {
    uint32_t m_nFirst;
    uint32_t m_nSecond;
};

class CExoArrayListPair {
public:
    CArrayPairEntry* m_pElement;
    int32_t m_nNum;
    int32_t m_nArraySize;

    void Allocate(int32_t nSize);
    void Add(const CArrayPairEntry& entry);
};

void CExoArrayListPair::Add(const CArrayPairEntry& entry) {
    if (m_nNum == m_nArraySize) {
        Allocate(m_nArraySize ? (m_nArraySize * 2) : 8);
    }
    m_pElement[m_nNum] = entry;
    m_nNum++;
}
