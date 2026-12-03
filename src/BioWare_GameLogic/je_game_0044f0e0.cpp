// Function: je_game_0044f0e0
// Address:  0x0044f0e0 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:47:53.708Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044f0e0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x0044F0E0, 84 bytes, 27 instructions, ret 0x4) that resolves an indirect 16-bit resource or action ID from nested table arrays and dispatches a chained method call through a global sub-manager. Struct layout and offsets on this: +0x08 holds EntryA* (element stride 132 = 0x84 bytes, strength-reduced via shl 5 + add), +0x10 holds EntryC* (element stride 44 = 0x2C bytes, strength-reduced via 3*x -> 6*x -> 12*x - x = 11*x), and +0x38 holds the active EntryA index. EntryA+0x1C points to EntryB* (element stride 24 = 0x18 bytes, indexed by stack argument indexB at [esp+0x8]), whose +0x14 int32 field provides the index into EntryC, from which the uint16 field at EntryC+0x2A is zero-extended. ABI/codegen rationale: saving g_pGlobal->m_pSub (+0xA0 on the global singleton) into a local after computing idxC causes MSVC 2003 (/O2) to preserve `this` in EAX (`mov eax, ecx`), load the sub-manager pointer into ECX prior to the stride-44 multiply-by-11 sequence, and pass (uint32_t id, 1, 0.25f [0x3E800000]) to je_game_00424700 before invoking je_game_004b8550 on the returned pointer in EAX. Edge cases: none of the pointer dereferences (`m_pArrayA`, `m_pEntries`, `m_pArrayC`, `g_pGlobal`, `m_pSub`, or the return value of je_game_00424700) or array indices (`m_nIndexA`, `indexB`, `idxC`) are bounds- or null-checked.
 */

#include "je_common.h"

struct TargetObj {
    void Method2();
};

struct SubManager {
    TargetObj* Method1(uint32_t id, int32_t flag, float weight);
};

struct GlobalManager {
    uint8_t pad00[0xa0];
    SubManager* m_pSub;
};

extern GlobalManager* g_pGlobal;

struct EntryB {
    uint8_t pad00[0x14];
    int32_t m_nIndex;
};

struct EntryA {
    uint8_t pad00[0x1c];
    EntryB* m_pEntries;
    uint8_t pad20[0x64];
};

struct EntryC {
    uint8_t pad00[0x2a];
    uint16_t m_wId;
};

struct GameLogicObj {
    uint8_t pad00[0x08];
    EntryA* m_pArrayA;
    uint32_t pad0c;
    EntryC* m_pArrayC;
    uint8_t pad14[0x24];
    int32_t m_nIndexA;

    void sub_0044f0e0(int32_t indexB);
};

void GameLogicObj::sub_0044f0e0(int32_t indexB) {
    int32_t idxC = m_pArrayA[m_nIndexA].m_pEntries[indexB].m_nIndex;
    SubManager* sub = g_pGlobal->m_pSub;
    sub->Method1(m_pArrayC[idxC].m_wId, 1, 0.25f)->Method2();
}
