// Function: je_crt_0054d4a0
// Address:  0x0054d4a0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:20:05.556Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054d4a0
/*
 * Notes:
 * Table lookup helper (`CCreatureSlotResolver::FindSlotIndex`) in `Engine_Runtime_CRT.cpp` (VA 0x0054d4a0, 39 bytes), called by `0x0054db10` to map an object's 32-bit identifier at offset `+0x298` to its zero-based slot index in a 9-element global lookup table.
 * 
 * Calling convention & layout: `__thiscall` (or `__stdcall`, `this` unused) taking a single pointer parameter `pCreature` on the stack (`[esp+0x4]`) and cleaning 4 bytes on return (`ret 0x4`). Reads a 32-bit integer `m_nCreatureTypeId` at `pCreature + 0x298` and compares it against the 9-entry `uint32_t` array `g_aCreatureSlotTable` at VA `0x0075b868` (first entry `0x1fc9c`).
 * 
 * Algorithm & side effects: Pure read-only query with no side effects. If `pCreature == NULL`, branches directly to return `-1`. Otherwise hoists `pCreature->m_nCreatureTypeId` into `ECX`, iterates `i` from `0` to `8` in `EAX`, and returns `i` immediately upon finding `pCreature->m_nCreatureTypeId == g_aCreatureSlotTable[i]`. If no entry matches after all 9 iterations, returns `-1` (`or eax, 0xffffffff`).
 * 
 * Edge cases & invariants: Null-safe on `pCreature == NULL` (returns `-1`). Returns the first matching index in `[0, 8]` if duplicate values exist in `g_aCreatureSlotTable`, or `-1` when not found.
 * 
 * Compiler codegen: Under MSVC 7.1 `/O2 /Ob2 /Oy /G7`, comparing `pCreature->m_nCreatureTypeId` directly inside the `for` loop causes the optimizer to hoist the member load into `ECX` while keeping `pCreature` in `ECX` beforehand (`mov ecx, [esp+4]; test ecx, ecx; je; mov ecx, [ecx+0x298]`), and `/G7` emits `add eax, 0x1` instead of `inc eax`.
 */

#include "je_common.h"

struct CCreatureObject {
    uint8_t m_aPad000[0x298];
    uint32_t m_nCreatureTypeId;
};

extern uint32_t g_aCreatureSlotTable[9];

class CCreatureSlotResolver {
public:
    int32_t FindSlotIndex(const CCreatureObject* pCreature);
};

int32_t CCreatureSlotResolver::FindSlotIndex(const CCreatureObject* pCreature) {
    if (pCreature != 0) {
        for (int32_t i = 0; i < 9; ++i) {
            if (pCreature->m_nCreatureTypeId == g_aCreatureSlotTable[i]) {
                return i;
            }
        }
    }
    return -1;
}
