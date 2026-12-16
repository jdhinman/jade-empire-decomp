// Function: je_ai_00424a80
// Address:  0x00424a80 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T20:02:41.517Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00424a80
/*
 * Notes:
 * je_ai_00424a80 (AI_Pathing_WalkMesh.cpp, VA 0x00424A80, 48 B, 15 insns): 64-bit helper — loads global g_pThing, thiscalls QueryBase() on g_pThing->m_p4 (64-bit result in eax:edx), computes the 64-bit difference (this->u64@0x160 - this->u64@0x158) in ecx:edi via sub/sbb, then adds: add eax,ecx / adc edx,edi. Push/pop esi+edi guard this and callee-saved edi across the call. The single-expression source form is decisive: named temporaries reverse the register-pair assignment. Caller je_game_00488bb0. Register mapping: eax:edx = running 64-bit result; ecx:edi = diff temporaries; esi = this.
 */

#include "je_common.h"

struct CSub { __int64 QueryBase(); };
struct CThing { void* m_p0; CSub* m_p4; };
extern CThing* g_pThing;
struct CX {
    unsigned char m_pad00[0x158];
    __int64 m_u64Base; // +0x158
    __int64 m_u64A;    // +0x160
    __int64 GetDelta();
};

__int64 CX::GetDelta() {
    return g_pThing->m_p4->QueryBase() + (m_u64A - m_u64Base);
}
