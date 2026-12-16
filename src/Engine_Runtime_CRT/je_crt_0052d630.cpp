// Function: je_crt_0052d630
// Address:  0x0052d630 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:08:23.713Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052d630
/*
 * Notes:
 * Subsystem & Purpose: CGuiPanelController::DispatchPanelKeyPrev (VA 0x0052d630, 68 bytes, 14 instructions, Engine_Runtime_CRT.cpp / Aurora GUI panel key-event dispatcher) is the exact sibling of DispatchPanelKeyNext (0x0052d680, key code 0x2f). It clears panel state bit 2 (mask 0x04 at +0x49) and dispatches navigation key code 0x2e to whichever of two embedded child GUI controls is active.
 * 
 * Calling Convention & Registers: Frameless MSVC __thiscall / __fastcall method taking CGuiPanelController* pPanel in ECX and one 32-bit stack parameter nKeyCode at [esp+0x4] (overwritten in place with 0x2e and cleaned by the tail-called target's ret 0x4).
 * 
 * Struct Layouts & Offsets (CGuiPanelController* in ECX):
 * - +0x49 (unsigned char m_nPanelFlags): bit 2 (0x04) is unconditionally cleared via and BYTE PTR [ecx+0x49], 0xfb.
 * - +0xeac (CGuiControlSubObject m_PrimaryControl): embedded child control with vtable pointer at +0xeac (slot 6 at +0x18 = OnKeyEvent) and active/visible state flag byte at +0xee4 (+0x38 within sub-object).
 * - +0x13f8 (CGuiControlSubObject m_SecondaryControl): second embedded child control with vtable pointer at +0x13f8 (slot 6 at +0x18) and state flag byte at +0x1430 (+0x38 within sub-object).
 * 
 * Algorithm, Edge Cases & MSVC .NET 2003 Codegen: Loads mask 1 into AL (mov al, 0x1), tests m_PrimaryControl.m_nStateFlags & 1; only when the primary control is inactive and m_SecondaryControl is active does it tail-call m_SecondaryControl's vtable slot +0x18 with 0x2e, falling back to m_PrimaryControl's slot +0x18 in all other cases (including when both are inactive). Under cl.exe 13.10 (/O2 /Oy), modeling the virtual tail-dispatch with explicit vtable pointers and __fastcall EDX passthrough keeps EDX reserved across both tail-calls, preventing scratch-register round-robin from assigning EDX to the second branch and reproducing EAX on both indirect tail jumps (14/14 instructions, 68/68 bytes, stack_delta=0).
 */

#include "je_common.h"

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

void __fastcall DispatchPanelKeyPrev(CGuiPanelController* pPanel, int nReserved, int nKeyCode)
{
    (void)nKeyCode;
    pPanel->m_nPanelFlags &= ~0x04;
    if (!(pPanel->m_PrimaryControl.m_nStateFlags & 1) && (pPanel->m_SecondaryControl.m_nStateFlags & 1))
        pPanel->m_SecondaryControl.m_pVTable->m_pOnKeyEvent(&pPanel->m_SecondaryControl, nReserved, 0x2e);
    else
        pPanel->m_PrimaryControl.m_pVTable->m_pOnKeyEvent(&pPanel->m_PrimaryControl, nReserved, 0x2e);
}
