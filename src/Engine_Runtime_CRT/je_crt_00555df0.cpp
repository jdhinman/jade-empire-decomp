// Function: je_crt_00555df0
// Address:  0x00555df0 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:19:06.201Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00555df0
/*
 * Notes:
 * Purpose: forwards the fixed event code 0x2e to the sub-object embedded at +0xd4 of the owning screen, via that sub-object's virtual method in vtable slot 6 (offset 0x18), which takes one int event id. Signature: void __thiscall SendEvent(int nUnused), ret 4; the caller's argument is discarded and overwritten by the constant. The thunk tail-calls with ecx = this + 0xd4, so the callee's ret 4 pops the original argument slot. Sibling at 0x00555e10 uses the same member offset with event 0x2f, and 0x00556100 uses 0x2e on a member at +0xbe4, so 0x2e/0x2f look like a paired event set (for example begin/end) raised on different widgets. Modding: change the constant to raise another event; the member offset selects which widget receives it. Compiler note (MSVC 2003 /O2): the tail call needs the wrapper to own a stack argument; a zero-argument wrapper emits push/call/ret instead.
 */

struct CWidget {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void Notify(int nEvent);
};
struct CScreenD {
    char m_aPad[0xd4];
    CWidget m_Widget;
    void SendEvent(int nUnused);
};
void CScreenD::SendEvent(int nUnused)
{
    m_Widget.Notify(0x2e);
}
