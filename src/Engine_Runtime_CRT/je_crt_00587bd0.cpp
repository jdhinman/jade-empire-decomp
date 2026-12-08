// Function: je_crt_00587bd0
// Address:  0x00587bd0 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:19:39.805Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00587bd0
/*
 * Notes:
 * Purpose: forwards the fixed event code 0x2f to the sub-object embedded at +0x1248 of the owning screen, via that sub-object's virtual method in vtable slot 6 (offset 0x18), which takes one int event id. Signature: void __thiscall SendEvent(int nUnused), ret 4; the caller's argument is discarded and overwritten by the constant. The thunk tail-calls with ecx = this + 0x1248, so the callee's ret 4 pops the original argument slot. This is the same event code (0x2f) raised by the sibling thunks at 0x005548e0 (+0xd9c), 0x00555e10 (+0xd4) and 0x00556120 (+0xbe4), so the screens share a common dismiss-style event. Modding: change the constant to raise another event; the member offset selects the target widget. Compiler note (MSVC 2003 /O2): the tail call needs the wrapper to own a stack argument; a zero-argument wrapper emits push/call/ret instead.
 */

struct CWidget {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void Notify(int nEvent);
};
struct CScreenH {
    char m_aPad[0x1248];
    CWidget m_Widget;
    void SendEvent(int nUnused);
};
void CScreenH::SendEvent(int nUnused)
{
    m_Widget.Notify(0x2f);
}
