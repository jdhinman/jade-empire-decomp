// Function: je_crt_0052d680
// Address:  0x0052d680 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:36:49.040Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052d680
/*
 * Notes:
 * GUI panel key-event dispatcher in Engine_Runtime_CRT.cpp (registered alongside its sibling handler for key code 0x2e) that clears a panel state bit and forwards key code 0x2f to whichever of two embedded child controls is active.
 * 
 * Parameters & Struct Layout:
 * - pPanel (ECX, __thiscall / __fastcall first arg): CGuiPanelController* containing:
 *   - +0x49: m_nPanelFlags (uint8_t); bit 2 (mask 0x04) is cleared unconditionally via `and BYTE PTR [ecx+0x49], 0xfb`.
 *   - +0xeac: m_PrimaryControl (CGuiControlSubObject), with vtable pointer at +0xeac and state flag byte at +0xee4 (+0x38 within subobject).
 *   - +0x13f8: m_SecondaryControl (CGuiControlSubObject), with vtable pointer at +0x13f8 and state flag byte at +0x1430 (+0x38 within subobject).
 * - nKeyCode ([esp+0x4], 1 stack arg cleaned by callee): incoming callback argument, overwritten with 0x2f before tail-dispatching to vtable slot +0x18 (7th virtual method).
 * 
 * Algorithm & Codegen:
 * - If m_PrimaryControl is inactive (`!(flags & 1)`) and m_SecondaryControl is active (`flags & 1`), tail-calls m_SecondaryControl's vtable slot +0x18 with 0x2f; otherwise tail-calls m_PrimaryControl's slot +0x18 with 0x2f.
 * - Modeling the virtual dispatch via explicit vtable pointers with __fastcall EDX passthrough keeps EDX reserved across both tail-calls, reproducing MSVC 7.1's exact EAX reuse on both indirect jumps.
 */

struct CGuiControlVTable
{
    void* m_pVFunc00;
    void* m_pVFunc04;
    void* m_pVFunc08;
    void* m_pVFunc0C;
    void* m_pVFunc10;
    void* m_pVFunc14;
    void (__fastcall *m_pOnKeyEvent)(void* pControl, int nReserved, int nKeyCode);
};

struct CGuiControlSubObject
{
    CGuiControlVTable* m_pVTable;
    unsigned char m_pad04[0x34];
    unsigned char m_nStateFlags;
};

struct CGuiPanelController
{
    unsigned char m_pad00[0x49];
    unsigned char m_nPanelFlags;
    unsigned char m_pad4A[0xeac - 0x4a];
    CGuiControlSubObject m_PrimaryControl;
    unsigned char m_padEE8[0x13f8 - 0xee8];
    CGuiControlSubObject m_SecondaryControl;
};

void __fastcall DispatchPanelKeyNext(CGuiPanelController* pPanel, int nReserved, int nKeyCode)
{
    (void)nKeyCode;
    pPanel->m_nPanelFlags &= ~0x04;
    if (!(pPanel->m_PrimaryControl.m_nStateFlags & 1) && (pPanel->m_SecondaryControl.m_nStateFlags & 1))
        pPanel->m_SecondaryControl.m_pVTable->m_pOnKeyEvent(&pPanel->m_SecondaryControl, nReserved, 0x2f);
    else
        pPanel->m_PrimaryControl.m_pVTable->m_pOnKeyEvent(&pPanel->m_PrimaryControl, nReserved, 0x2f);
}
