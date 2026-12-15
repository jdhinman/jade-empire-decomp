// Function: je_game_004d80d0
// Address:  0x004d80d0 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:58:20.934Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d80d0
/*
 * Notes:
 * Game-object event/state node initializer (`CGameEventNode::Initialize`) in `BioWare_GameLogic.cpp`, called from several game-object setup routines to reset node flags and allocate its 4-entry pointer slot table.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, preserved in `esi`): `CGameEventNode*` with:
 *   - `+0x04`: `uint32_t m_nFlags` (cleared to `0`, then bit `0x2` set)
 *   - `+0x08`: `uint32_t m_oidOwner` (initialized from global `g_InvalidObjectId` = `0xffffffff`)
 *   - `+0x1c`: `int m_nState` (set to `0`)
 *   - `+0x34`: `void** m_pSlotTable` (heap-allocated 4-pointer / 16-byte array)
 *   - `+0x38`: `int m_nActiveIndex` (set to `-1`)
 * 
 * Algorithm & Side Effects:
 * Clears `m_nFlags` to `0`, sets `m_nActiveIndex = -1`, copies `g_InvalidObjectId` into `m_oidOwner`, zeroes `m_nState`, sets flag bit `0x2` on `m_nFlags`, allocates a 16-byte (`4 * sizeof(void*)`) slot table via `operator new`, and zeroes all four pointer entries in a 4-iteration loop.
 * 
 * Compiler Codegen:
 * Compiled as `__thiscall` (`ret` with 0 stack args, saving only `esi`). Clearing `m_nFlags` with `memset` and setting bit `0x2` through `uint32_t* pFlags` reproduces `mov DWORD PTR [esi+0x4], 0x0` followed by `or DWORD PTR [esi+0x4], 0x2` in exact order after `m_nState = 0`, while the `do-while` loop preserves the non-unrolled `add eax, 4; cmp eax, 0x10; jl` loop reloading `m_pSlotTable`.
 */

#include "je_common.h"
#include <string.h>

extern const uint32_t g_InvalidObjectId;

class CGameEventNode {
public:
    unsigned char m_pad00[0x04];
    uint32_t m_nFlags;
    uint32_t m_oidOwner;
    unsigned char m_pad0c[0x10];
    int m_nState;
    unsigned char m_pad20[0x14];
    void** m_pSlotTable;
    int m_nActiveIndex;

    void Initialize();
};

void CGameEventNode::Initialize() {
    memset(&m_nFlags, 0, sizeof(m_nFlags));
    m_nActiveIndex = -1;
    m_oidOwner = g_InvalidObjectId;
    m_nState = 0;
    uint32_t* pFlags = &m_nFlags;
    *pFlags |= 2;
    m_pSlotTable = new void*[4];
    int i = 0;
    do {
        m_pSlotTable[i] = 0;
        ++i;
    } while (i < 4);
}
