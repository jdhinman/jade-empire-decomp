// Function: je_ui_005240b0
// Address:  0x005240b0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:42:24.637Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005240b0
/*
 * Notes:
 * Role & Subsystem:
 * Four-component color/rect setter (CGuiMenuControl::SetColor) in the BioWare Aurora GUI menu subsystem (UI_GUI_Menus.cpp). Copies a 16-byte 4-float structure (RGBA color or 4-component bounds) into the control's embedded field at offset +0x1f0.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CGuiMenuControl instance.
 *   - Offset +0x1f0 (m_color): Embedded 16-byte CGuiColor4 (r, g, b, a) structure.
 * - pColor ([esp+0x4]): Const pointer to the source 16-byte CGuiColor4 value.
 * 
 * Algorithm & Side Effects:
 * Performs a shallow 16-byte structure assignment (m_color = *pColor) copying all four 32-bit components sequentially into [this + 0x1f0 .. +0x1ff]. Pure leaf setter with no external calls or validation.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) advances ECX by 0x1f0 once (add ecx,0x1f0) and unrolls the 16-byte struct copy into four 32-bit register load/store pairs (using EDX for the first three dwords and reusing EAX for the fourth) without spilling any callee-saved registers, finishing with ret 0x4.
 */

struct CGuiColor4 {
    float r;
    float g;
    float b;
    float a;
};

class CGuiMenuControl {
public:
    unsigned char m_pad00[0x1f0];
    CGuiColor4 m_color;

    void SetColor(const CGuiColor4* pColor);
};

void CGuiMenuControl::SetColor(const CGuiColor4* pColor) {
    m_color = *pColor;
}
