// Function: je_game_0048a530
// Address:  0x0048a530 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:13.023Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a530
/*
 * Notes:
 * BioWare_GameLogic.cpp __stdcall helper at VA 0x0048A530 (82 bytes, ret 0x8 taking two unused 32-bit stack arguments). Reads the global manager pointer, caches its subobject at offset +0x9C into a local (scheduled into EDI before the branch), and checks the subobject at offset +0xA0. If +0xA0 is non-null and its __thiscall getter (0x004246D0) returns a non-null pointer, it re-fetches +0xA0->getter()->value (0x004B5550); otherwise it passes 0. It then calls the +0x9C subobject's __thiscall method (0x00694940) with that value. MSVC optimizes the final check into branchless neg/sbb/and 0x63/add 0xFFFFFF9D, returning 0 when non-zero or -99 when zero.
 */

#include "je_common.h"

struct InnerObj {
    int32_t GetValue();
};

struct SubObjA0 {
    InnerObj *GetInner();
};

struct SubObj9C {
    int32_t Check(int32_t val);
};

struct GameManager {
    uint8_t pad00[0x9c];
    SubObj9C *m_pObj9C;
    SubObjA0 *m_pObjA0;
};

extern GameManager *g_pGameManager;

int32_t __stdcall sub_0048a530(int32_t a, int32_t b) {
    SubObj9C *pObj9C = g_pGameManager->m_pObj9C;
    int32_t val = 0;
    if (g_pGameManager->m_pObjA0 != 0 && g_pGameManager->m_pObjA0->GetInner() != 0) {
        val = g_pGameManager->m_pObjA0->GetInner()->GetValue();
    }
    if (!pObj9C->Check(val)) {
        return -99;
    }
    return 0;
}
