// Function: je_crt_00556120
// Address:  0x00556120 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:19:07.091Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00556120
/*
 * Notes:
 * Purpose: forwards the fixed event code 0x2f to the sub-object embedded at +0xbe4 of the owning screen, via that sub-object's virtual method in vtable slot 6 (offset 0x18), which takes one int event id. Signature: void __thiscall SendEvent(int nUnused), ret 4; the caller's argument is discarded and overwritten by the constant. The thunk tail-calls with ecx = this + 0xbe4, so the callee's ret 4 pops the original argument slot. Sibling at 0x00556100 targets the same member with event 0x2e, and 0x005548e0 raises 0x2f on a member at +0xd9c, so 0x2e/0x2f look like a paired event set raised on different widgets. Modding: change the constant to raise another event; the member offset selects which widget receives it. Compiler note (MSVC 2003 /O2): the tail call needs the wrapper to own a stack argument; a zero-argument wrapper emits push/call/ret instead.
 */

struct CWidget {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void Notify(int nEvent);
};
struct CScreenE {
    char m_aPad[0xbe4];
    CWidget m_Widget;
    void SendEvent(int nUnused);
};
void CScreenE::SendEvent(int nUnused)
{
    m_Widget.Notify(0x2f);
}
