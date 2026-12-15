// Function: je_game_00667160
// Address:  0x00667160 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:17:26.828Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00667160
/*
 * Notes:
 * Role and subsystem:
 * Default constructor for CGameStateSlotTable (BioWare_GameLogic.cpp), an embedded sub-object initialized by the parent game-state manager constructor at 0x00667200 alongside sibling state tables (0x00667020, 0x00667070, 0x006670c0).
 * 
 * Struct layout and offsets:
 * - +0x000..+0x053 (84 bytes): int m_aSlotMasks[21] — zero-initialized bitmask/header block (21 dwords).
 * - +0x054 (4 bytes): int m_nActiveCount — active entry count initialized to 0.
 * - +0x058..+0x107 (176 bytes): int m_aSlotIds[44] — 44 slot identifiers initialized to -1 (0xFFFFFFFF, unassigned).
 * - +0x108..+0x1b7 (176 bytes): int m_aSlotDefaults[44] — 44 default slot values populated via GetDefaultSlotValue(i) (callee at 0x0040a920, which maps slot indices 0..43 through a jump table to default values 0, 1, 3, or 4).
 * 
 * Algorithm and side effects:
 * Iterates i from 0 to 43 (`0x2c`), setting m_aSlotIds[i] = -1 and calling GetDefaultSlotValue(i) to populate m_aSlotDefaults[i]. After the loop, clears the 84-byte m_aSlotMasks array to zero via memset and sets m_nActiveCount to 0. Returns `this` in EAX per standard MSVC __thiscall constructor ABI.
 * 
 * Compiler codegen details:
 * MSVC 7.1 (/O2 /Oi) strength-reduces the loop pointer to EDI = &m_aSlotDefaults[0] (`ebx + 0x108`) and writes `m_aSlotIds[i]` via `[edi - 0xb0]`, incrementing EDI by 4 per iteration. The 84-byte memset is lowered to `xor eax, eax; mov edi, ebx; mov ecx, 0x15; rep stosd`, and EAX (still 0) is reused to zero `m_nActiveCount` at `[ebx + 0x54]` before returning `ebx` in EAX.
 */

#include "je_common.h"
#include <string.h>

class CGameStateSlotTable
{
public:
    int m_aSlotMasks[21];
    int m_nActiveCount;
    int m_aSlotIds[44];
    int m_aSlotDefaults[44];

    CGameStateSlotTable();
    int GetDefaultSlotValue(int nSlotIndex);
};

CGameStateSlotTable::CGameStateSlotTable()
{
    for (int i = 0; i < 44; ++i)
    {
        m_aSlotIds[i] = -1;
        m_aSlotDefaults[i] = GetDefaultSlotValue(i);
    }
    memset(m_aSlotMasks, 0, sizeof(m_aSlotMasks));
    m_nActiveCount = 0;
}
