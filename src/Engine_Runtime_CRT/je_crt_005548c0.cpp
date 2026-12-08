// Function: je_crt_005548c0
// Address:  0x005548c0 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:08:58.158Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005548c0
/*
 * Notes:
 * sub_005548c0 is a __thiscall forwarding method on a large owner object (at least 0xda0 bytes). It embeds a polymorphic sub-object at offset 0xd9c (that sub-object's vtable pointer lives at this+0xd9c). The method ignores its own single dword stack argument and calls the sub-object's 7th virtual (slot 6, byte offset 0x18) with the constant 0x2e (46). MSVC 7.1 /O2 emits this as a sibling tail call: it rewrites the caller's argument slot [esp+4] with 0x2e, sets ECX to this+0xd9c, and jmps through the vtable, so the callee's ret 4 cleans up for both frames. This pattern appears when a generic event or command entry point maps to a fixed notification code; 0x2e is likely an enum value such as a command, message or state id. MSVC 2003 keeps vtable dispatch even for a call on a concrete embedded member, so a direct member call reproduces the indirect jmp. Hooking slot 6 of the sub-object's class catches this path along with every other caller.
 */

struct CSubSystem
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Notify(int nCode);
};

struct COwner
{
    char       m_aData[0xd9c];
    CSubSystem m_SubSystem;

    void ForwardNotify(int nIgnored);
};

void COwner::ForwardNotify(int nIgnored)
{
    m_SubSystem.Notify(0x2e);
}
