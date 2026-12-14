// Function: je_crt_00589cf0
// Address:  0x00589cf0 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:04:22.314Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00589cf0
/*
 * Notes:
 * CGuiPanel::OnControlFocusEvent is a GUI panel event callback registered for event ID 0x1D on an Aurora Engine UI panel class (thiscall, 2 stack parameters cleaned via ret 0x8).
 * 
 * Parameters:
 * - this (ECX): Pointer to the owning CGuiPanel instance.
 * - pControl ([esp+0x8]): Pointer to the CGuiControl that originated or received the UI event.
 * - pEventData ([esp+0xC]): Unused event payload pointer retained for the standard two-argument GUI callback signature.
 * 
 * Key struct layout offsets on CGuiPanel:
 * - +0x0000: Primary vtable pointer; virtual slot +0x08 (SetFocusControl) takes (CGuiControl*, int32_t) via __thiscall.
 * - +0x02C4: Embedded primary CGuiControl member (m_primaryControl).
 * - +0x1790: Embedded secondary CGuiControl member (m_secondaryControl).
 * - +0x1A68: 32-bit state flag (m_bNeedsRefresh) set to 1 when focus is redirected.
 * 
 * Algorithm & side effects:
 * The callback compares pControl against the address of the embedded m_secondaryControl at this+0x1790. If pControl points to any other control, the panel invokes its own virtual SetFocusControl method at vtable+0x08 with (&this->m_primaryControl, 0) and sets m_bNeedsRefresh at this+0x1A68 to 1. If pControl equals &this->m_secondaryControl, the handler returns immediately with no side effects.
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2 /Oy) preserves this in ESI while keeping ECX live across the branch so the virtual call through [edx+0x8] avoids reloading ECX from ESI. No stack frame or local variables are allocated, yielding a compact 43-byte (13-instruction) function.
 */

#include "je_common.h"

class CGuiControl {
public:
    uint32_t m_nReserved;
};

class CGuiPanel {
public:
    virtual void OnInitialize();
    virtual void OnShutdown();
    virtual void SetFocusControl(CGuiControl* pControl, int32_t bNotify);

    uint8_t m_pad04[0x2C0];
    CGuiControl m_primaryControl; // +0x2C4
    uint8_t m_pad2C8[0x14C8];
    CGuiControl m_secondaryControl; // +0x1790
    uint8_t m_pad1794[0x2D4];
    int32_t m_bNeedsRefresh; // +0x1A68

    void OnControlFocusEvent(CGuiControl* pControl, void* pEventData);
};

void CGuiPanel::OnControlFocusEvent(CGuiControl* pControl, void* pEventData) {
    (void)pEventData;
    if (pControl != &this->m_secondaryControl) {
        this->SetFocusControl(&this->m_primaryControl, 0);
        this->m_bNeedsRefresh = 1;
    }
}
