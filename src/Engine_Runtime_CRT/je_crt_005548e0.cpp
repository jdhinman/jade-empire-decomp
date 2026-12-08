// Function: je_crt_005548e0
// Address:  0x005548e0 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:18:39.863Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005548e0
/*
 * Notes:
 * Purpose: a thin UI/event thunk. It forwards the fixed event code 0x2f to a sub-object embedded at +0xd9c of the owning screen, by calling the sub-object's virtual method in vtable slot 6 (offset 0x18), which takes one int event id. Signature: void __thiscall SendEvent(int nUnused), ret 4. The caller-supplied argument is discarded and replaced by the constant. The thunk tail-calls (jmp [eax+0x18]) with ecx = this + 0xd9c, so the callee's own ret 4 cleans the original argument slot. Modding: to change which event is raised, change the constant; to retarget, change the member offset. Compiler notes (MSVC 2003 /O2): the tail call only appears when the wrapper itself has a stack argument whose slot can be reused; without the parameter it emits push/call/ret. The event code 0x2f is shared with the sibling thunk at 0x00555e10 (member at +0xd4), suggesting a common 'close/dismiss' style event across screens.
 */

struct CWidget {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void Notify(int nEvent);
};
struct CScreenB {
    char m_aPad[0xd9c];
    CWidget m_Widget;
    void SendEvent(int nUnused);
};
void CScreenB::SendEvent(int nUnused)
{
    m_Widget.Notify(0x2f);
}
