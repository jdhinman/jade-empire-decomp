// Function: je_game_004e6ad0
// Address:  0x004e6ad0 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:47:07.678Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e6ad0
/*
 * Notes:
 * CPlayerCreature::GetHenchmanFlag (0x004E6AD0, cplayercreature.cpp) is a read-only __thiscall accessor on the player creature object that retrieves a per-henchman byte flag from the fixed 13-slot follower table embedded in CPlayerCreature.
 * 
 * Layout & Parameters:
 * - ECX: CPlayerCreature* this. At offset +0xA34 lies m_aHenchmen[13], an array of 13 SHenchmanRecord entries of 140 bytes (0x8C) each. Neighboring CPlayerCreature methods confirm the record layout: byte flags at +0x00 (m_aFlags[4], offset +0xA34), 32-bit stat/state entries starting at +0x04 (offset +0xA38), and a 32-bit field at +0x50 (offset +0xA84).
 * - [esp+0x4]: int nHenchmanIndex (valid range 0..12).
 * - [esp+0x8]: int nFlagIndex (byte offset into the record's flag array).
 * - Return: uint8_t in AL (zero-extended by callers such as the NWScript handler at 0x0048DF70, which defaults nFlagIndex to 0 when only one script argument is supplied).
 * 
 * Behavior & Edge Cases:
 * - Rejects out-of-range nHenchmanIndex (< 0 or >= 13) by returning 0 without touching memory.
 * - Does not bounds-check nFlagIndex; callers are responsible for passing a valid flag slot index.
 * - Pure query with no side effects.
 * 
 * Codegen Notes:
 * - Under MSVC 7.1 /O2, the 140-byte element stride is strength-reduced into ((idx * 8 - idx) * 5) * 4 via lea/sub/lea/lea instead of imul, followed by a single indexed byte load from [eax + ecx + 0xA34] and callee-cleaned ret 8.
 */

#include "je_common.h"

struct SHenchmanRecord {
    uint8_t m_aFlags[4];
    uint32_t m_aData[34];
};

class CPlayerCreature {
public:
    uint8_t m_pad000[0xA34];
    SHenchmanRecord m_aHenchmen[13];

    uint8_t GetHenchmanFlag(int nHenchmanIndex, int nFlagIndex);
};

uint8_t CPlayerCreature::GetHenchmanFlag(int nHenchmanIndex, int nFlagIndex) {
    if (nHenchmanIndex < 0 || nHenchmanIndex >= 13) {
        return 0;
    }
    return m_aHenchmen[nHenchmanIndex].m_aFlags[nFlagIndex];
}
