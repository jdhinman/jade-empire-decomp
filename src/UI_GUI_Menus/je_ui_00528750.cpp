// Function: je_ui_00528750
// Address:  0x00528750 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:48:12.082Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00528750
/*
 * Notes:
 * CGuiElement::Initialize (UI_GUI_Menus.cpp, 47 bytes, __thiscall) initializes a GUI sub-element's bounding extent and visual state from definition structs. It is called during menu widget construction and layout (for example by widget setup routines that configure paired visual sub-elements such as normal and highlight frames).
 * 
 * Parameters & Layout:
 * - this (ECX): Pointer to a polymorphic CGuiElement instance (4-byte vtable pointer at +0x00).
 * - pExtent ([esp+4]): Pointer to a 16-byte POD CGuiExtent (left, top, width, height) copied into this->m_extent at offset +0x04..+0x13.
 * - pVisualDef ([esp+8]): Pointer to a CGuiVisualDef descriptor forwarded to the embedded CGuiVisualState subobject at offset +0x58.
 * 
 * Behavior & Invariants:
 * The method copies all 16 bytes of *pExtent into m_extent and then calls m_visualState.CopyFromDef(pVisualDef), which copies three 16-byte visual/color fields (at subobject offsets +0x20, +0x30, +0x40), updates bitfield flags at +0x1c, and transfers associated resource handles. Both input pointers must be valid and non-null; no null checks or heap allocations are performed directly in this routine.
 * 
 * Codegen Notes:
 * Under MSVC 7.1 /O2, the 16-byte POD struct assignment lowers to four 32-bit mov pairs through esi/edx with lea eax, [ecx+0x4], followed by add ecx, 0x58 for the member call and callee-cleaned ret 0x8.
 */

#include "je_common.h"

struct CGuiExtent {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

struct CGuiVisualDef;

struct CGuiVisualState {
    void CopyFromDef(const CGuiVisualDef* pDef);
};

class CGuiElement {
public:
    virtual ~CGuiElement();

    void Initialize(const CGuiExtent* pExtent, const CGuiVisualDef* pVisualDef);

    CGuiExtent m_extent;
    uint8_t m_pad14[0x44];
    CGuiVisualState m_visualState;
};

void CGuiElement::Initialize(const CGuiExtent* pExtent, const CGuiVisualDef* pVisualDef) {
    m_extent = *pExtent;
    m_visualState.CopyFromDef(pVisualDef);
}
