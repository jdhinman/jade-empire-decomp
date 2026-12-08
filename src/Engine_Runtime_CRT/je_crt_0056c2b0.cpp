// Function: je_crt_0056c2b0
// Address:  0x0056c2b0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:22:10.655Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056c2b0
/*
 * Notes:
 * Purpose: a UI screen's release/deactivate thunk. It clears bit 2 of the flag byte at +0x49 and then notifies an embedded polymorphic widget at +0xf88 with event 0x2f via vtable slot 6 (offset 0x18). Signature: void __thiscall Release(int nUnused), ret 4; the caller argument is discarded and replaced by the constant. The tail call uses ecx = this + 0xf88, and the callee's own ret 4 pops the original argument slot. This is the same thunk shape as the siblings at 0x0056b430/0x0056b450 (+0x84c) and 0x00517eb0/0x00517ed0 (+0x398), each screen type carrying its own widget offset. Modding: drop the flag assignment to leave the bit set; change the constant to raise a different event. Compiler notes (MSVC 2003 /O2): declare the flags as unsigned char bitfields to get a single 'and byte ptr [ecx+0x49],0xfb'; omitting the ignored stack parameter yields push/call/ret rather than a tail jmp.
 */

struct CWidget {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void Notify(int nEvent);
};
struct CScreenO {
    char m_aPad[0x49];
    unsigned char m_bFlagA : 1;
    unsigned char m_bFlagB : 1;
    unsigned char m_bFlagC : 1;
    char m_aPad2[0xf88 - 0x4a];
    CWidget m_Widget;
    void Release(int nUnused);
};
void CScreenO::Release(int nUnused)
{
    m_bFlagC = 0;
    m_Widget.Notify(0x2f);
}
