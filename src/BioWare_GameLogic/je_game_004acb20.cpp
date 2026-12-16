// Function: je_game_004acb20
// Address:  0x004acb20 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:23:39.672Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004acb20
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora/Odyssey gameplay logic helper in BioWare_GameLogic.cpp (CCombatStyleInfo::GetStyleRankLimit). Queried by both AI decision logic and multiple UI screens (6 direct callers across AI and UI subsystems) to map an object's byte-sized category field into a discrete integer limit/value.
 * 
 * Parameters & Struct Layout:
 * __thiscall member function taking no stack arguments (plain ret, this in ECX). Reads an unsigned 8-bit category/tier field at byte offset +0x3c (m_nStyleCategory) of the object instance.
 * 
 * Algorithm & Side Effects:
 * Pure read-only lookup with no side effects or memory writes. Dispatches on m_nStyleCategory via a dense 5-entry switch jump table covering values 1 through 5:
 * - case 1: returns 3
 * - case 2: returns 5
 * - case 3, 4, 5: returns 7
 * - default (0 or >= 6): returns 0
 * 
 * Edge Cases & Codegen Notes:
 * Any category outside [1, 5] safely falls through to the default branch returning 0. MSVC 7.1 (/O2) zero-extends BYTE PTR [ecx+0x3c] with movzx, subtracts 1 via add eax, 0xffffffff, range-checks against 4 via unsigned cmp/ja, and emits an inline 5-entry direct jump table (20 bytes) immediately following the default xor eax, eax; ret epilogue, matching all 13 instructions and 60 total bytes (including jump table) exactly.
 */

#include "je_common.h"

class CCombatStyleInfo {
public:
    unsigned char m_pad00[0x3c];
    unsigned char m_nStyleCategory;

    int GetStyleRankLimit();
};

int CCombatStyleInfo::GetStyleRankLimit() {
    switch (m_nStyleCategory) {
    case 1:
        return 3;
    case 2:
        return 5;
    case 3:
    case 4:
    case 5:
        return 7;
    default:
        return 0;
    }
}
