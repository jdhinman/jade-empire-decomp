// Function: je_crt_0051e8c0
// Address:  0x0051e8c0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:02:48.343Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051e8c0
/*
 * Notes:
 * CGuiScrollHost::NotifyScrollEvent (0x0051e8c0, 17 B) forwards a UI event code along with the host pointer to its embedded CGuiScrollSubControl member at offset +0x54.
 * 
 * Parameters & Layout:
 * - this (ecx): CGuiScrollHost instance with embedded CGuiScrollSubControl m_ScrollControl at offset +0x54.
 * - nEvent (int, [esp+0x04]): event code forwarded to m_ScrollControl.DispatchEvent (0x0052ab70).
 * 
 * Behavior & Invariants:
 * 1. Pushes nEvent and this onto the stack, adjusts ecx by +0x54 to address m_ScrollControl, and calls DispatchEvent (0x0052ab70).
 * 2. Returns the integer status code from DispatchEvent in eax and cleans 4 bytes of stack arguments (ret 0x4).
 * 3. Performs no validation or state changes on CGuiScrollHost prior to delegation.
 * 
 * Compiler Codegen Notes:
 * Compiles to a 6-instruction __thiscall thunk (mov eax,[esp+4]; push eax; push ecx; add ecx,0x54; call; ret 4) with zero stack frame.
 */

struct CGuiScrollHost;

struct CGuiScrollSubControl {
    int DispatchEvent(CGuiScrollHost* pHost, int nEvent);
};

struct CGuiScrollHost {
    unsigned char m_pad00[0x54];
    CGuiScrollSubControl m_ScrollControl;

    int NotifyScrollEvent(int nEvent);
};

int CGuiScrollHost::NotifyScrollEvent(int nEvent) {
    return m_ScrollControl.DispatchEvent(this, nEvent);
}
