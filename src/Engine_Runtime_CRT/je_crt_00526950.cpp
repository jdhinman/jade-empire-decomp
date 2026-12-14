// Function: je_crt_00526950
// Address:  0x00526950 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:02:49.508Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00526950
/*
 * Notes:
 * CGuiListHost::NotifyListEvent (0x00526950, 17 B) delegates an incoming UI event code along with the host widget pointer to its embedded CGuiListSubControl member at offset +0x14.
 * 
 * Parameters & Layout:
 * - this (ecx): CGuiListHost instance containing embedded CGuiListSubControl m_ListControl at offset +0x14.
 * - nEvent (int, [esp+0x04]): event identifier forwarded to m_ListControl.DispatchEvent (0x0052b2a0).
 * 
 * Behavior & Invariants:
 * 1. Pushes nEvent and this onto the stack, adjusts ecx by +0x14 to point to m_ListControl, and calls DispatchEvent (0x0052b2a0).
 * 2. Returns the result of DispatchEvent in eax and cleans 4 bytes of stack arguments (ret 0x4).
 * 3. No local state or validation is performed in the wrapper.
 * 
 * Compiler Codegen Notes:
 * Compiles to a 6-instruction __thiscall forwarding thunk (mov eax,[esp+4]; push eax; push ecx; add ecx,0x14; call; ret 4) with zero stack frame.
 */

struct CGuiListHost;

struct CGuiListSubControl {
    int DispatchEvent(CGuiListHost* pHost, int nEvent);
};

struct CGuiListHost {
    unsigned char m_pad00[0x14];
    CGuiListSubControl m_ListControl;

    int NotifyListEvent(int nEvent);
};

int CGuiListHost::NotifyListEvent(int nEvent) {
    return m_ListControl.DispatchEvent(this, nEvent);
}
