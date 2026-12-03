// Function: je_game_00418d60
// Address:  0x00418d60 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:43:55.988Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00418d60
/*
 * Notes:
 * Purpose: Resets runtime state fields and a 3D vector on a game logic object in BioWare_GameLogic.cpp (invoked by callers at 0x0041c0a0 and 0x00499af0).
 * Struct layout (min size 0x234 bytes): +0x3c..+0x44 (Vector3 m_v3c, 12 bytes) is initialized component-wise from global Vector3 g_vDefault; +0x84/+0x88 (uint32_t, cleared in +0x88 then +0x84 order), +0x98/+0x9c (uint32_t), +0xcc/+0xd0 (uint32_t), and +0x230 (uint32_t) are zeroed; +0x160 (uint32_t state/active flag) is set to 1.
 * ABI & Codegen Rationale: Implicit __thiscall (this in ECX, 0 stack args, plain ret). Under MSVC /O2, eax is zeroed once via xor eax, eax and reused across all eight 32-bit zero stores (saving code size over immediate-0 stores), while +0x160 uses a direct immediate store of 1. Component-wise .x/.y/.z assignment from g_vDefault emits direct edx loads/stores into [ecx+0x3c/0x40/0x44], whereas aggregate struct assignment would emit lea edx, [ecx+0x3c] and spill esi.
 * Edge cases: Requires non-null this pointer; leaves EAX == 0 on return due to the hoisted zero register.
 */

#include "je_common.h"

extern Vector3 g_vDefault;

struct CGameObject {
    uint8_t pad0[0x3c];
    Vector3 m_v3c;
    uint8_t pad1[0x84 - 0x48];
    uint32_t m_u84;
    uint32_t m_u88;
    uint8_t pad2[0x98 - 0x8c];
    uint32_t m_u98;
    uint32_t m_u9c;
    uint8_t pad3[0xcc - 0xa0];
    uint32_t m_ucc;
    uint32_t m_ud0;
    uint8_t pad4[0x160 - 0xd4];
    uint32_t m_u160;
    uint8_t pad5[0x230 - 0x164];
    uint32_t m_u230;

    void sub_00418d60();
};

void CGameObject::sub_00418d60() {
    m_ucc = 0;
    m_ud0 = 0;
    m_u88 = 0;
    m_u84 = 0;
    m_v3c.x = g_vDefault.x;
    m_v3c.y = g_vDefault.y;
    m_v3c.z = g_vDefault.z;
    m_u230 = 0;
    m_u98 = 0;
    m_u9c = 0;
    m_u160 = 1;
}
