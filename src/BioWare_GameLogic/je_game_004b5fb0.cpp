// Function: je_game_004b5fb0
// Address:  0x004b5fb0 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:30.603Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b5fb0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method sub_004b5fb0 (VA 0x004b5fb0, 81 bytes, 2 stack args, ret 0x8, returns x87 float on ST(0)). Looks up a float field at offset +0xb4 from a sub-object retrieved via an indexed slot in an embedded array wrapper at this+0x4c. Layout: GameLogicObj+0x4c holds EntryArray::element (pointer to 188-byte / 0xbc-stride Entry188 records, indexed via lea/shl/sub/add/add), and GameLogicObj+0x50 holds EntryArray::num (uint32_t). Entry188+0x00 holds TargetObj*, TargetObj+0x0c holds SubObj*, and SubObj::GetValObj(uint32_t key) (je_crt_0046a570, __thiscall ret 0x4) returns ValObj* whose float value is at +0xb4. Edge cases: EntryArray::Get(idx) performs an unsigned bounds check (idx < num, jae) returning NULL if out of range, and sub_004b5fb0 returns 0.0f if Get(idx) is NULL. Calling Get(idx) on the embedded EntryArray twice alongside inline TargetObj::GetSub() reproduces the un-CSE'd second bounds check, shared idx*0xbc scaling in eax, esi spill for element, and mov eax,[eax+0xc] before mov ecx,eax.
 */

#include "je_common.h"

struct ValObj {
    uint8_t pad00[0xb4];
    float m_fVal;
};

struct SubObj {
    ValObj* GetValObj(uint32_t key);
};

struct TargetObj {
    uint32_t pad00[3];
    SubObj* m_pSub;
    SubObj* GetSub() { return m_pSub; }
};

struct Entry188 {
    TargetObj* m_pTarget;
    uint32_t pad04[46];
};

struct EntryArray {
    Entry188* element;
    uint32_t num;
    TargetObj* Get(uint32_t idx) {
        return (idx < num) ? element[idx].m_pTarget : 0;
    }
};

struct GameLogicObj {
    uint8_t pad00[0x4c];
    EntryArray m_entries;

    float sub_004b5fb0(uint32_t key, uint32_t idx);
};

float GameLogicObj::sub_004b5fb0(uint32_t key, uint32_t idx) {
    if (m_entries.Get(idx)) {
        return m_entries.Get(idx)->GetSub()->GetValObj(key)->m_fVal;
    }
    return 0.0f;
}
