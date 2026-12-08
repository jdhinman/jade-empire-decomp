// Function: je_crt_0052f6b0
// Address:  0x0052f6b0 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:21:02.793Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052f6b0
/*
 * Notes:
 * sub_0052f6b0 is a 13-byte non-virtual __thiscall helper that takes one dword stack argument and ignores it. It calls the object's own 16th virtual function (slot index 15, byte offset 0x3c) with the constant 1 (TRUE). Because caller and callee share the same stack footprint (thiscall with one dword), MSVC 7.1 /O2 emits a sibling tail call: it overwrites the caller's argument slot [esp+4] with 1, loads the vtable into EAX and jumps through [eax+0x3c], so the callee's 'ret 4' cleans up for both frames. This shape typically comes from a convenience wrapper such as Enable()/Show()/Activate() that calls a virtual SetEnabled(BOOL)/SetVisible(BOOL) with TRUE, or from an overridden virtual whose base-class signature has a parameter this implementation ignores. Slot 15 (+0x3c) is also the creature/object cast slot in the script handler sub_00483e90, but that is a different class hierarchy, so the slots are unrelated. Modders should hook vtable slot 15 on the concrete class to catch every enable/disable path, not just this TRUE-only wrapper.
 */

#define PAD1(a) virtual void Pad##a();
#define PAD10(a) PAD1(a##0) PAD1(a##1) PAD1(a##2) PAD1(a##3) PAD1(a##4) PAD1(a##5) PAD1(a##6) PAD1(a##7) PAD1(a##8) PAD1(a##9)

struct CEngineObject
{
    PAD10(a)
    PAD1(b0) PAD1(b1) PAD1(b2) PAD1(b3) PAD1(b4)
    virtual void SetEnabled(int bEnabled);

    void Enable(int nIgnored);
};

void CEngineObject::Enable(int nIgnored)
{
    SetEnabled(1);
}
