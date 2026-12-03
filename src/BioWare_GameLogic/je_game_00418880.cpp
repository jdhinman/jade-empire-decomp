// Function: je_game_00418880
// Address:  0x00418880 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:50:57.844Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00418880
/*
 * Notes:
 * Purpose: Resets/initializes state fields on a BioWare_GameLogic object (class member __thiscall taking one 32-bit stack argument, returning void with ret 0x4). Struct offsets: +0x3c..+0x44 holds a 3D vector/triple (m_v3C.x/y/z) copied component-wise from a global constant/default Vector3; +0x84 and +0x88 hold two 32-bit fields cleared to 0 (with +0x88 written before +0x84); +0x98 and +0x9c hold two 32-bit fields cleared to 0; +0xcc and +0xd0 hold state/flag dwords where +0xcc receives (+0xd0 & ~0x100) and +0xd0 receives (+0xd0 & ~0x180); +0x230 stores the single 32-bit stack argument. ABI & codegen rationale: MSVC 2003 /O2 encodes ~0x100 and ~0x80 masks via byte-register instructions (and ah, 0xfe; and al, 0x7f), preserves eax=0 from xor eax, eax across the edx-based global vector loads and argument store to reuse eax for +0x98/+0x9c, and requires member-wise .x/.y/.z assignment rather than whole-struct Vector3 assignment to avoid lea+push esi. Edge cases: no branches or null checks; assumes valid `this` in ecx and clears bits 7 and 8 of +0xd0 while preserving all other flag bits.
 */

#include "je_common.h"

extern Vector3 g_vInit3C;

class CGameLogicObj {
public:
    uint8_t pad00[0x3c];
    Vector3 m_v3C;
    uint8_t pad48[0x3c];
    uint32_t m_u84;
    uint32_t m_u88;
    uint8_t pad8C[0x0c];
    uint32_t m_u98;
    uint32_t m_u9C;
    uint8_t padA0[0x2c];
    uint32_t m_uCC;
    uint32_t m_uD0;
    uint8_t padD4[0x15c];
    uint32_t m_u230;

    void sub_00418880(uint32_t val);
};

void CGameLogicObj::sub_00418880(uint32_t val) {
    uint32_t flags = m_uD0 & ~0x100u;
    m_uCC = flags;
    m_uD0 = flags & ~0x80u;
    m_u88 = 0;
    m_u84 = 0;
    m_v3C.x = g_vInit3C.x;
    m_v3C.y = g_vInit3C.y;
    m_v3C.z = g_vInit3C.z;
    m_u230 = val;
    m_u98 = 0;
    m_u9C = 0;
}
