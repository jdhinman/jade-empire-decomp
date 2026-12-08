// Function: je_crt_00517eb0
// Address:  0x00517eb0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:20:15.534Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00517eb0
/*
 * Notes:
 * Purpose: a UI screen's 'release/deactivate' thunk. It clears a flag bit (bit 2 of the byte at +0x49, the third bit of the screen's packed state flags) and then notifies an embedded polymorphic widget at +0x398 with event 0x2e via vtable slot 6 (offset 0x18). Signature: void __thiscall Release(int nUnused), ret 4; the caller argument is discarded and replaced by the constant. The tail call uses ecx = this + 0x398 and leaves the callee to pop the original argument slot. The identical shape appears at 0x00517ed0 (same member, event 0x2f) and 0x0053c680 (member at +0x220c, event 0x2f), so 0x2e/0x2f are a begin/end style pair raised after clearing the same flag bit. Modding: if the flag bit needs to stay set, remove the assignment; changing the constant raises a different event. Compiler notes (MSVC 2003 /O2): declare the flags as unsigned char bitfields so the store becomes a single 'and byte ptr [ecx+0x49],0xfb'; without the ignored stack parameter the call is emitted as push/call/ret instead of a tail jmp.
 */

struct CWidget {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void Notify(int nEvent);
};
struct CScreenI {
    char m_aPad[0x49];
    unsigned char m_bFlagA : 1;
    unsigned char m_bFlagB : 1;
    unsigned char m_bFlagC : 1;
    char m_aPad2[0x398 - 0x4a];
    CWidget m_Widget;
    void Release(int nUnused);
};
void CScreenI::Release(int nUnused)
{
    m_bFlagC = 0;
    m_Widget.Notify(0x2e);
}
