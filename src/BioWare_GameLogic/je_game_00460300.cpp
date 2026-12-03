// Function: je_game_00460300
// Address:  0x00460300 (1148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:21:59.155Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00460300
/*
 * Notes:
 * Purpose: CAnimTableContainer::sub_00460300 (VA 0x00460300, BioWare_GameLogic.cpp) is a category dispatcher that forwards a lookup key to one of 11 embedded 24-byte animation/resource entry tables (each handled by callee je_anim_0045f1e0) based on the second stack argument, returning null (0) for unsupported categories. Struct layout: this (ECX) holds two 0x18-byte tables at offsets 0x00 and 0x18, a 4-byte member at 0x30, and nine contiguous 0x18-byte tables at 0x34, 0x4c, 0x64, 0x7c, 0x94, 0xac, 0xc4, 0xdc, and 0xf4 (totaling 0x10c bytes). ABI and codegen: Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope), it uses __thiscall with 3 stack arguments (ret 0xc). The first stack argument [esp+0x4] is unused (likely kept for interface or virtual-dispatch compatibility); [esp+0x8] is biased by -2 and range-checked via unsigned cmp eax, 0xd (covering cases 2..15) before indexing a direct 14-entry jump table. Because callee je_anim_0045f1e0 is __thiscall with 1 stack argument (ret 4) while sub_00460300 cleans 12 bytes (ret 0xc), MSVC cannot tail-call and emits separate mov eax/edx, [esp+0xc]; push; add ecx, offset; call; ret 0xc blocks in exact source order, alternating eax and edx across consecutive arms and omitting add ecx for offset 0x00. Edge cases and modding: Values below 2, above 15, or hitting the 3 unmapped gap slots within 2..15 branch directly to xor eax, eax; ret 0xc. Modders extending categories should check callers (e.g., je_crt_0040f770, je_crt_00410a70, je_crt_00410b60, je_crt_004295c0, je_ai_0042a3b0) and inspect the raw binary jump table at 0x00460300 to confirm which three enum IDs in 2..15 map to default.
 */

#include "je_common.h"

struct CAnimEntryTable {
    uint32_t m_fields[6];
    void* FindEntry(uint32_t key);
};

struct CAnimTableContainer {
    CAnimEntryTable m_table00;
    CAnimEntryTable m_table18;
    uint32_t m_pad30;
    CAnimEntryTable m_table34;
    CAnimEntryTable m_table4c;
    CAnimEntryTable m_table64;
    CAnimEntryTable m_table7c;
    CAnimEntryTable m_table94;
    CAnimEntryTable m_tableac;
    CAnimEntryTable m_tablec4;
    CAnimEntryTable m_tabledc;
    CAnimEntryTable m_tablef4;

    void* sub_00460300(uint32_t unusedArg, int category, uint32_t key);
};

void* CAnimTableContainer::sub_00460300(uint32_t unusedArg, int category, uint32_t key) {
    (void)unusedArg;
    switch (category) {
    case 2:
        return m_table34.FindEntry(key);
    case 3:
        return m_table4c.FindEntry(key);
    case 4:
        return m_table64.FindEntry(key);
    case 5:
        return m_table7c.FindEntry(key);
    case 6:
        return m_table94.FindEntry(key);
    case 7:
        return m_tableac.FindEntry(key);
    case 8:
        return m_table00.FindEntry(key);
    case 9:
        return m_table18.FindEntry(key);
    case 10:
        return m_tablec4.FindEntry(key);
    case 11:
        return m_tabledc.FindEntry(key);
    case 15:
        return m_tablef4.FindEntry(key);
    default:
        return 0;
    }
}
