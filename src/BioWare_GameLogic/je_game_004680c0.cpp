// Function: je_game_004680c0
// Address:  0x004680c0 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:40:19.821Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004680c0
/*
 * Notes:
 * Purpose: Constructor for a polymorphic 48-byte (0x30) timed 3D-vector interpolation/motion controller object in BioWare_GameLogic.cpp (called by je_game_00468820). Struct layout: +0x00 vtable pointer (const void*), +0x04..+0x0C m_vStart (3-float vector with default zeroing constructor), +0x10..+0x18 m_vEnd (3-float vector with default zeroing constructor), +0x1C m_fElapsed (float initialized to 0.0f), +0x20 m_fInvDuration (float storing reciprocal 1.0f / fDuration, or 0.0f if fDuration == 0.0f), +0x24 m_nField24 (uint32_t from stack arg at esp+0x20), +0x28 m_nField28 (uint32_t from stack arg at esp+0x28), +0x2C m_nField2C (uint32_t from stack arg at esp+0x24). ABI & Codegen Rationale: Standard MSVC __thiscall constructor taking 10 DWORDs (40 bytes, ret 0x28) on the stack and returning this in eax. Because both vector members have default constructors zeroing x/y/z before the constructor body copies the by-value vector parameters, MSVC emits the six zero stores at [ecx+0x04..0x18] immediately after installing the vtable and does not dead-store-eliminate them prior to the memberwise copies. Using a ternary expression (fDuration == 0.0f) ? 0.0f : (1.0f / fDuration) ensures both branches yield their result on x87 ST(0) with a single fstp to [ecx+0x20] and allows the zeroed eax register to expire at [ecx+0x1C] right before fnstsw ax. Edge Cases: Guards against division-by-zero when fDuration == 0.0f by storing 0.0f into m_fInvDuration; NaN durations fall through the jp parity check into the division arm, matching IEEE-754 unordered comparison semantics of fucompp/test ah,0x44/jp.
 */

#include "je_common.h"

struct InitVec3 {
    float x, y, z;
    InitVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct sub_004680c0 {
    virtual void Destroy();
    InitVec3 m_vStart;
    InitVec3 m_vEnd;
    float m_fElapsed;
    float m_fInvDuration;
    uint32_t m_nField24;
    uint32_t m_nField28;
    uint32_t m_nField2C;

    sub_004680c0(InitVec3 vStart, InitVec3 vEnd, float fDuration, uint32_t nA, uint32_t nB, uint32_t nC);
};

sub_004680c0::sub_004680c0(InitVec3 vStart, InitVec3 vEnd, float fDuration, uint32_t nA, uint32_t nB, uint32_t nC) {
    m_vStart = vStart;
    m_vEnd = vEnd;
    m_fElapsed = 0.0f;
    m_fInvDuration = (fDuration == 0.0f) ? 0.0f : (1.0f / fDuration);
    m_nField2C = nB;
    m_nField24 = nA;
    m_nField28 = nC;
}
