// Function: je_render_006175a0
// Address:  0x006175a0 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:50:57.866Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006175a0
/*
 * Notes:
 * Role & Subsystem: Renderer material/node channel-update dispatcher in Aurora_Renderer_D3D9.cpp (VA 0x006175A0, 47 bytes). Sequentially submits three contiguous 12-byte channel blocks embedded inside the object to the cdecl render channel processor at 0x005D1F10.
 * 
 * Parameters & Struct Layout: Uses __thiscall (this in ECX, 0 stack args, void return). CAuroraMaterialNode contains three adjacent 12-byte (0x0C) CRenderChannelData structures starting at offset +0x78: m_primaryChannel at +0x78, m_secondaryChannel at +0x84, and m_tertiaryChannel at +0x90. Each is passed by address to the free cdecl helper UpdateRenderChannel(int32_t nFlags, CRenderChannelData* pChannel) (0x005D1F10).
 * 
 * Algorithm, Side Effects & Edge Cases: Saves ESI for `this` and invokes UpdateRenderChannel three times in order: `(4, &m_primaryChannel)`, `(8, &m_secondaryChannel)`, and `(8, &m_tertiaryChannel)`. Unconditional straight-line execution with no null checks on `this` and no return value; all state mutations occur inside 0x005D1F10.
 * 
 * Compiler Codegen: MSVC 7.1 /O2 computes the first two member addresses with `lea eax, [esi+0x78]` and `lea ecx, [esi+0x84]`, optimizes the final address computation in-place with `add esi, 0x90` (since `esi` is dead after the third call), and batches all three cdecl stack cleanups into a single `add esp, 0x18` before `pop esi; ret`.
 */

#include "je_common.h"

struct CRenderChannelData {
    uint32_t m_nData0;
    uint32_t m_nData1;
    uint32_t m_nData2;
};

extern "C" void UpdateRenderChannel(int32_t nFlags, CRenderChannelData* pChannel);

class CAuroraMaterialNode {
public:
    uint8_t m_pad00[0x78];
    CRenderChannelData m_primaryChannel;
    CRenderChannelData m_secondaryChannel;
    CRenderChannelData m_tertiaryChannel;

    void UpdateAllChannels();
};

void CAuroraMaterialNode::UpdateAllChannels() {
    UpdateRenderChannel(4, &m_primaryChannel);
    UpdateRenderChannel(8, &m_secondaryChannel);
    UpdateRenderChannel(8, &m_tertiaryChannel);
}
