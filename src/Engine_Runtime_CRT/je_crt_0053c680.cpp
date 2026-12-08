// Function: je_crt_0053c680
// Address:  0x0053c680 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:20:16.459Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c680
/*
 * Notes:
 * Purpose: a UI screen's 'release/deactivate' thunk. It clears a flag bit (bit 2 of the byte at +0x49, the third bit of the screen's packed state flags) and then notifies an embedded polymorphic widget at +0x220c with event 0x2f via vtable slot 6 (offset 0x18). Signature: void __thiscall Release(int nUnused), ret 4; the caller argument is discarded and replaced by the constant. The tail call uses ecx = this + 0x220c and leaves the callee to pop the original argument slot. Siblings at 0x00517eb0 and 0x00517ed0 do the same on a widget at +0x398 with events 0x2e and 0x2f, so this is a larger screen type that raises the same end event on a later widget. Modding: if the flag bit needs to stay set, remove the assignment; changing the constant raises a different event. Compiler notes (MSVC 2003 /O2): declare the flags as unsigned char bitfields so the store becomes a single 'and byte ptr [ecx+0x49],0xfb'; without the ignored stack parameter the call is emitted as push/call/ret instead of a tail jmp.
 */

struct CWidget {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void Notify(int nEvent);
};
struct CScreenJ {
    char m_aPad[0x49];
    unsigned char m_bFlagA : 1;
    unsigned char m_bFlagB : 1;
    unsigned char m_bFlagC : 1;
    char m_aPad2[0x220c - 0x4a];
    CWidget m_Widget;
    void Release(int nUnused);
};
void CScreenJ::Release(int nUnused)
{
    m_bFlagC = 0;
    m_Widget.Notify(0x2f);
}
