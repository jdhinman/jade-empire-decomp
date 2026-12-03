// Function: je_game_004b6060
// Address:  0x004b6060 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:21.642Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6060
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x004B6060, 79 bytes, ret 0x8) taking two 32-bit stack arguments (arg1 at [esp+0x4], unsigned slot index idx at [esp+0x8]). Through this->m_pContainer (+0x0C), it validates idx against Container::m_nCount (+0x50) via unsigned comparison and checks that the 188-byte (0xBC) slot entry pointer at Container::m_pSlots (+0x4C) offset +0x00 is non-null. If either check fails, it returns 0. Otherwise it invokes the inlined Container::GetSubObj(idx) helper (which re-checks bounds via GetEntry(idx) and reads Entry::m_pSubObj at +0x0C), calls SubObj::sub_0046a570(arg1) (__thiscall), and returns the 32-bit field at offset +0xB0 of the returned object. Calling GetSubObj(idx) and binding its result to a local pointer reproduces both the redundant bounds check (reusing eax = 188 * idx) and the mov eax, [eax+0xc] / mov ecx, eax call setup.
 */

#include "je_common.h"

struct InnerResult {
    uint8_t pad00[0xb0];
    uint32_t m_nValue;
};

struct SubObj {
    InnerResult* sub_0046a570(uint32_t arg1);
};

struct Entry {
    uint8_t pad00[0x0c];
    SubObj* m_pSubObj;
};

struct Slot {
    Entry* m_pEntry;
    uint8_t pad04[184];
};

struct Container {
    uint8_t pad00[0x4c];
    Slot* m_pSlots;
    uint32_t m_nCount;

    Entry* GetEntry(uint32_t idx) {
        return (idx < m_nCount) ? m_pSlots[idx].m_pEntry : 0;
    }
    SubObj* GetSubObj(uint32_t idx) {
        return GetEntry(idx)->m_pSubObj;
    }
};

struct Owner {
    uint8_t pad00[0x0c];
    Container* m_pContainer;

    uint32_t sub_004b6060(uint32_t arg1, uint32_t idx);
};

uint32_t Owner::sub_004b6060(uint32_t arg1, uint32_t idx) {
    if (idx < m_pContainer->m_nCount && m_pContainer->m_pSlots[idx].m_pEntry != 0) {
        SubObj* s = m_pContainer->GetSubObj(idx);
        return s->sub_0046a570(arg1)->m_nValue;
    }
    return 0;
}
