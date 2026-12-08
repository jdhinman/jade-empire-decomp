// Function: je_crt_00552770
// Address:  0x00552770 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:18:39.451Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00552770
/*
 * Notes:
 * Purpose: a thin UI/event thunk. It forwards a fixed event code (0xd) to a sub-object embedded at +0x35a8 of the owning screen, by calling that sub-object's virtual method in vtable slot 6 (offset 0x18), which takes one int event id. Signature: void __thiscall SendEvent(int nUnused), ret 4. The caller-supplied argument is discarded and replaced by the constant. The thunk tail-calls (jmp [eax+0x18]) with ecx = this + 0x35a8, so the callee's own ret 4 cleans the original argument slot. Modding: to change which event is raised, change the constant; to retarget, change the member offset. Compiler notes (MSVC 2003 /O2): the tail call only appears when the wrapper itself has a stack argument whose slot can be reused. Without the parameter it emits push/call/ret. Sibling thunks in the same address range (0x00552770..0x00556140) share this exact shape with different offsets and event codes, so the same pattern should match them.
 */

struct CWidget {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void Notify(int nEvent);
};
struct CScreenA {
    char m_aPad[0x35a8];
    CWidget m_Widget;
    void SendEvent(int nUnused);
};
void CScreenA::SendEvent(int nUnused)
{
    m_Widget.Notify(0xd);
}
