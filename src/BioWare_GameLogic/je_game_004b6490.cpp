// Function: je_game_004b6490
// Address:  0x004b6490 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:33:29.944Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6490
/*
 * Notes:
 * Purpose: Cleanup method on a GameLogic object that frees an optional heap-allocated sub-structure and its three owned heap buffers, then resets the pointer to null. Struct offsets: On GameLogic (`this` in ECX), offset `0x54c` (`m_pData`) points to `SubData` (size >= 0x50 bytes). `SubData` holds owned pointers at offsets `0x04` (`m_pField04`), `0x28` (`m_pField28`), and `0x4c` (`m_pField4C`), deleted in order `0x04`, `0x4c`, `0x28` before `m_pData` itself. ABI/codegen rationale: `__thiscall` member function taking 0 stack arguments (`ret`). Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), `ECX` is saved in `ESI`; after each `operator delete` (`je_crt_006b2306`) call, `[esi+0x54c]` is reloaded because the compiler assumes the external call could alias member storage. All four `__cdecl` argument pops are coalesced into a single `add esp, 0x10` before `[esi+0x54c]` is cleared to 0. Edge cases: If `m_pData` is null, the function returns immediately; the three child fields rely on `operator delete(nullptr)` being a safe no-op.
 */

#include "je_common.h"

struct SubData {
    uint8_t pad0[0x4];
    void* m_pField04;
    uint8_t pad8[0x20];
    void* m_pField28;
    uint8_t pad2c[0x20];
    void* m_pField4C;
};

class GameLogic {
public:
    uint8_t pad0[0x54c];
    SubData* m_pData;
    void sub_004b6490();
};

void GameLogic::sub_004b6490() {
    if (m_pData) {
        delete (uint8_t*)m_pData->m_pField04;
        delete (uint8_t*)m_pData->m_pField4C;
        delete (uint8_t*)m_pData->m_pField28;
        delete m_pData;
        m_pData = 0;
    }
}
