// Function: je_crt_00517e90
// Address:  0x00517e90 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:22:11.502Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00517e90
/*
 * Notes:
 * Purpose: tells the embedded widget at +0x398 of a screen to handle event 0x0d with parameter 1, ignoring whatever the caller passed. Signature: void __thiscall Forward(int nUnusedA, int nUnusedB), ret 8. The widget is polymorphic and its virtual slot 6 (offset 0x18) takes (int nEvent, int nParam). The thunk tail-calls with ecx = this + 0x398 after overwriting both argument slots, so the callee's ret 8 cleans the caller's frame. Sibling 0x00517e70 raises event 0x19 with parameter 1 on the same widget; the one-argument thunk at 0x00552770 raises the same 0x0d on a different screen's widget, so 0x0d looks like an activation event. Compiler notes (MSVC 2003 /O2): the wrapper must declare both stack parameters or the compiler emits push/push/call/ret instead of a jmp tail call.
 */

struct CWidget {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void Notify(int nEvent, int nParam);
};
struct CScreenP {
    char m_aPad[0x398];
    CWidget m_Widget;
    void Forward(int nUnusedA, int nUnusedB);
};
void CScreenP::Forward(int nUnusedA, int nUnusedB)
{
    m_Widget.Notify(0xd, 1);
}
