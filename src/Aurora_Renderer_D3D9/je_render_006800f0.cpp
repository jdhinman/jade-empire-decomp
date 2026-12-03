// Function: je_render_006800f0
// Address:  0x006800f0 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:01:07.389Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006800f0
/*
 * Notes:
 * Purpose: Teardown/reset helper in Aurora_Renderer_D3D9.cpp (VA 0x006800f0, 88 bytes) that clears renderer state fields, tears down an owned helper object, and stamps a global 64-bit timer/counter value. Struct offsets on this (AuroraRenderer / AuroraRendererBase): +0x20 (uint32_t m_nField20, zeroed unconditionally at entry), +0x2c (uint32_t m_nField2c, zeroed before null-checking +0x30), +0x30 (SubObj* m_pSubObj30, non-virtual destructor je_crt_00459970 followed by __cdecl operator delete je_crt_006b2306 and nulling +0x30), +0x44 (uint32_t m_nField44, non-zero check triggers je_game_0067e670). Globals: g_pGlobalA->+0x4 (TimerObj* passed in ECX to je_res_00653190 returning uint64_t in EAX:EDX) and g_pGlobalB->+0x50/+0x54 (uint64_t m_nTimestamp). ABI/codegen rationale: Uses implicit __thiscall (ECX saved in ESI, 0 stack args, plain ret); caching g_pGlobalB in a local before the 64-bit getter keeps it in ESI across the call (avoiding post-call reload), and writing +0x20 via a local pointer preserves source store-before-load ordering ahead of +0x44. Edge cases: safely skips helper call when +0x44 is 0 and skips destruction/delete when +0x30 is null.
 */

#include "je_common.h"

struct SubObj {
    ~SubObj();
};

struct TimerObj {
    uint64_t GetCounter();
};

struct GlobalA {
    uint32_t pad0;
    TimerObj* m_pTimer;
};

struct GlobalB {
    uint8_t pad0[0x50];
    uint64_t m_nTimestamp;
};

extern GlobalA* g_pGlobalA;
extern GlobalB* g_pGlobalB;
void Helper_0067e670();

struct AuroraRendererBase {
    uint8_t pad0[0x20];
    uint32_t m_nField20;
    uint8_t pad24[0x8];
    uint32_t m_nField2c;
    SubObj* m_pSubObj30;
};

struct AuroraRenderer : public AuroraRendererBase {
    uint8_t pad34[0x10];
    uint32_t m_nField44;

    void sub_006800f0();
};

void AuroraRenderer::sub_006800f0() {
    uint32_t* p20 = &m_nField20;
    *p20 = 0;
    if (m_nField44) {
        Helper_0067e670();
    }
    m_nField2c = 0;
    if (m_pSubObj30) {
        delete m_pSubObj30;
        m_pSubObj30 = 0;
    }
    GlobalB* pB = g_pGlobalB;
    pB->m_nTimestamp = g_pGlobalA->m_pTimer->GetCounter();
}
