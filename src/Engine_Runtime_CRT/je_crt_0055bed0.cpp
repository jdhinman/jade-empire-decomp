// Function: je_crt_0055bed0
// Address:  0x0055bed0 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:08:03.477Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055bed0
/*
 * Notes:
 * CGuiPanelDerived::Draw is a scoped bitfield-override wrapper in Engine_Runtime_CRT.cpp (__thiscall, this in ECX, single 32-bit stack parameter nRenderFlags cleaned by ret 4).
 * 
 * Algorithm and struct offsets:
 * - Preserves this in ESI and extracts bit 1 of the 32-bit bitfield word at offset +0x10c into EDI (`shr edi, 1; and edi, 1`), representing a 1-bit unsigned bitfield member (m_bDrawHighlight) following bit 0.
 * - Queries the embedded subobject at offset +0x80 (`lea ecx, [esi+0x80]`) by calling 0x00529e30. If the query returns non-zero, clears bit 1 of the bitfield at +0x10c (`and DWORD PTR [esi+0x10c], 0xfffffffd`).
 * - Delegates to the base-class implementation at 0x0051c9c0, forwarding nRenderFlags on the stack with ECX = this.
 * - Restores bit 1 of the bitfield at +0x10c from the saved value in EDI using MSVC 7.1's standard bitfield-insertion idiom (`lea ecx, [edi+edi]; xor ecx, [esi+0x10c]; and ecx, 2; xor [esi+0x10c], ecx`).
 * 
 * Codegen and invariants:
 * - Using an unsigned 1-bit bitfield at bit 1 (`uint32_t m_bFlag0 : 1; uint32_t m_bDrawHighlight : 1;`) and a `uint32_t` local for the saved bit reproduces both the logical right shift (`shr` + `and 1`) and the branchless XOR-mask bitfield writeback on exit.
 * - Only bit 1 of the flags word at +0x10c is touched by the save/restore; any other bits mutated during the base call at 0x0051c9c0 remain intact.
 */

#include "je_common.h"

class CGuiSubControl {
public:
    int IsSuppressingBorder() const;
};

class CGuiPanelBase {
public:
    uint8_t m_pad00[0x80];
    CGuiSubControl m_subControl;
    uint8_t m_pad81[0x8b];
    uint32_t m_bFlag0 : 1;
    uint32_t m_bDrawHighlight : 1;

    void DrawBase(int nRenderFlags);
};

class CGuiPanelDerived : public CGuiPanelBase {
public:
    void Draw(int nRenderFlags);
};

void CGuiPanelDerived::Draw(int nRenderFlags) {
    uint32_t bSavedHighlight = m_bDrawHighlight;
    if (m_subControl.IsSuppressingBorder()) {
        m_bDrawHighlight = 0;
    }
    CGuiPanelBase::DrawBase(nRenderFlags);
    m_bDrawHighlight = bSavedHighlight;
}
