// Function: je_crt_00457210
// Address:  0x00457210 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:41:43.155Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457210
/*
 * Notes:
 * Role & Subsystem: Bounds-checked fixed-array getter on an Aurora runtime/gameplay object (modeled as CInventorySlotTable::GetSlotId in Engine_Runtime_CRT.cpp) that returns the 32-bit integer entry at index nSlotIndex of a 20-element array at offset +0x1CC, or -1 if out of range.
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX, 1 signed int argument nSlotIndex at [esp+0x4]; returns int in EAX; callee cleans 4 bytes via ret 0x4).
 * - +0x1CC (80 B): m_anSlotIds[20] (int[20], indices 0..19).
 * 
 * Algorithm & Side Effects:
 * 1. Tests nSlotIndex < 0 (test eax, eax; jl) and nSlotIndex >= 20 (cmp eax, 0x14; jge).
 * 2. If out of range, returns -1 (or eax, 0xffffffff).
 * 3. Otherwise loads and returns m_anSlotIds[nSlotIndex] via mov eax, DWORD PTR [ecx+eax*4+0x1cc].
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Pure leaf getter with zero stack frame, zero memory writes, and zero callee-saved registers.
 * - MSVC 7.1 (/O2) preserves the signed two-branch range check and uses scaled indexed SIB addressing [ecx+eax*4+0x1cc].
 */

#include "je_common.h"

class CInventorySlotTable {
public:
    unsigned char m_pad000[0x1CC];
    int m_anSlotIds[20];

    int GetSlotId(int nSlotIndex);
};

int CInventorySlotTable::GetSlotId(int nSlotIndex) {
    if (nSlotIndex < 0 || nSlotIndex >= 20) {
        return -1;
    }
    return m_anSlotIds[nSlotIndex];
}
