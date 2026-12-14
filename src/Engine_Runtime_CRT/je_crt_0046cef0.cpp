// Function: je_crt_0046cef0
// Address:  0x0046cef0 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:46:58.172Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046cef0
/*
 * Notes:
 * Default constructor for a 44-byte (`0x2c`) fixed-capacity slot/ID table (`CSlotTable`) embedded as a member subobject inside a larger engine object constructed at `0x4f0390` (`Engine_Runtime_CRT.cpp`).
 * 
 * Parameters & Layout:
 * - `this` (`CSlotTable*`, in `ecx`): pointer to the 44-byte subobject being constructed.
 * - `+0x00..+0x24`: `int m_aSlots[10]` (10 consecutive 32-bit signed integers, each initialized to `-1` / `0xffffffff` as an empty/invalid slot sentinel).
 * - `+0x28`: `int m_nCount` (32-bit counter/state field initialized to `0`).
 * - Return value (`CSlotTable*`, in `eax`): returns `this` per standard MSVC `__thiscall` constructor ABI.
 * 
 * Algorithm & Side Effects:
 * - Straight-line initialization with no branches, heap allocations, or external calls.
 * - Writes `-1` (`0xffffffff`) to all 10 array entries (`+0x00` through `+0x24`), clears `+0x28` to `0`, and returns `this` in `eax`.
 * 
 * Edge Cases & Invariants:
 * - Assumes `this` is valid writable storage of at least `0x2c` bytes.
 * - Leaves the table in a canonical empty state where every slot holds the `-1` invalid sentinel and `m_nCount` is `0`.
 * 
 * Codegen Notes:
 * - Under MSVC 7.1 `/O2`, the compiler copies `ecx` into `eax` as the return value, loads `-1` into `ecx` via the 3-byte `or ecx, -1` idiom, emits 10 unrolled `mov DWORD PTR [eax+offset], ecx` stores, and finishes with `mov DWORD PTR [eax+0x28], 0` before `ret`.
 */

#include "je_common.h"

class CSlotTable {
public:
    int m_aSlots[10];
    int m_nCount;

    CSlotTable();
};

CSlotTable::CSlotTable()
{
    m_aSlots[0] = -1;
    m_aSlots[1] = -1;
    m_aSlots[2] = -1;
    m_aSlots[3] = -1;
    m_aSlots[4] = -1;
    m_aSlots[5] = -1;
    m_aSlots[6] = -1;
    m_aSlots[7] = -1;
    m_aSlots[8] = -1;
    m_aSlots[9] = -1;
    m_nCount = 0;
}
