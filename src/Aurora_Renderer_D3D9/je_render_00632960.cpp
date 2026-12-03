// Function: je_render_00632960
// Address:  0x00632960 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:26:52.225Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00632960
/*
 * Notes:
 * Purpose: Initializes a newly spawned particle's texture atlas frame index when random frame selection is enabled on the emitter definition. Struct offsets: AuroraEmitter (this in ECX) holds AuroraEmitterDef* m_pDef at +0x04, float m_fFrameStart at +0x9C, and float m_fFrameEnd at +0xA0; AuroraEmitterDef stores a 32-bit packed flag word at +0x1E4 where bit 5 (mask 0x20) enables random frame assignment; AuroraParticle (arg1, stack +0x04) stores int32_t m_nFrame at +0x50. ABI & codegen: Non-static __thiscall method taking one pointer argument (ret 0x4) with an 8-byte stack frame used for x87 FPU control word save/restore ([esp+0xA]) and integer conversion temporaries ([esp+0xC]). Under MSVC .NET 2003 (/O2 /Oi /G7), returning the bit-5 bitfield via an inline bool getter emits mov ecx / shr ecx, 5 / test cl, 1 instead of folding to test byte ptr 0x20; stdlib abs() lowers to branchless cdq/xor/sub whose ZF feeds the zero-guard jump directly; and float-to-int truncations emit inline fnstcw/fldcw/fistp sequences rather than __ftol2 calls. Edge cases: If bit 5 is clear, the particle frame is left untouched. If static_cast<int>(m_fFrameEnd - m_fFrameStart) + 1 evaluates to 0 (e.g., frameEnd - frameStart in (-2, -1]), the nRange != 0 guard prevents a divide-by-zero exception in rand() % nRange. Note that rand() % nRange is converted to float and added to m_fFrameStart before truncating back to int32_t, preserving fractional m_fFrameStart behavior.
 */

#include "je_common.h"
#include <stdlib.h>

struct AuroraEmitterDef {
    uint8_t m_pad0[0x1e4];
    uint32_t m_nFlagsLow : 5;
    uint32_t m_bRandomFrame : 1;

    bool GetRandomFrame() const { return m_bRandomFrame != 0; }
};

struct AuroraParticle {
    uint8_t m_pad0[0x50];
    int32_t m_nFrame;
};

class AuroraEmitter {
public:
    uint8_t m_pad0[0x4];
    AuroraEmitterDef* m_pDef;
    uint8_t m_pad8[0x94];
    float m_fFrameStart;
    float m_fFrameEnd;

    void sub_00632960(AuroraParticle* pParticle);
};

void AuroraEmitter::sub_00632960(AuroraParticle* pParticle) {
    if (m_pDef->GetRandomFrame()) {
        int nRange = abs(static_cast<int>(m_fFrameEnd - m_fFrameStart) + 1);
        if (nRange != 0) {
            int nRand = rand() % nRange;
            pParticle->m_nFrame = static_cast<int>(nRand + m_fFrameStart);
        }
    }
}
