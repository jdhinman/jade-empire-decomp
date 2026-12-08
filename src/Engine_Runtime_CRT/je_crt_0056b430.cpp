// Function: je_crt_0056b430
// Address:  0x0056b430 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:22:09.788Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056b430
/*
 * Notes:
 * Purpose: a UI screen's release/deactivate thunk. It clears bit 2 of the flag byte at +0x49 and then notifies an embedded polymorphic widget at +0x84c with event 0x2e via vtable slot 6 (offset 0x18). Signature: void __thiscall Release(int nUnused), ret 4; the caller argument is discarded and replaced by the constant. The tail call uses ecx = this + 0x84c, and the callee's own ret 4 pops the original argument slot. Its sibling at 0x0056b450 raises event 0x2f on the same widget, so 0x2e/0x2f form a begin/end event pair. The same family appears at +0x398, +0x220c, +0x23b4, +0x35a8, +0x4b8 and +0xf88, pointing to a shared base screen class. Modding: drop the flag assignment to leave the bit set; change the constant to raise a different event. Compiler notes (MSVC 2003 /O2): declare the flags as unsigned char bitfields to get a single 'and byte ptr [ecx+0x49],0xfb'; omitting the ignored stack parameter yields push/call/ret rather than a tail jmp.
 */

struct CWidget {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void Notify(int nEvent);
};
struct CScreenN {
    char m_aPad[0x49];
    unsigned char m_bFlagA : 1;
    unsigned char m_bFlagB : 1;
    unsigned char m_bFlagC : 1;
    char m_aPad2[0x84c - 0x4a];
    CWidget m_Widget;
    void Release(int nUnused);
};
void CScreenN::Release(int nUnused)
{
    m_bFlagC = 0;
    m_Widget.Notify(0x2e);
}
