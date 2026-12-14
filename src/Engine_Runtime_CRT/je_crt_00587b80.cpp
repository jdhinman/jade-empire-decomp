// Function: je_crt_00587b80
// Address:  0x00587b80 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:19:04.930Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00587b80
/*
 * Notes:
 * CGuiJournalPanel::ForwardControlEvent (VA 0x00587b80, 44 bytes) is a __thiscall UI event-forwarding callback in `Engine_Runtime_CRT.cpp` that filters incoming control notifications by event type and tail-dispatches matching events to an embedded polymorphic delegate at offset 0x1248.
 * 
 * Parameters and Layout:
 * - `this` (ECX): Pointer to the owning GUI panel (`CGuiJournalPanel`).
 * - `nControlId` (`[esp+0x4]`): Incoming control identifier, ignored and replaced with `0x19` (25) when forwarding.
 * - `nEventType` (`[esp+0x8]`): Event type code; only values `1` and `3` trigger forwarding. Both stack arguments are cleaned by the callee (`ret 0x8`).
 * - `this + 0x1248`: Embedded polymorphic subobject (`CGuiControlDelegate`) whose vtable slot 6 (offset `0x18`) implements `OnControlEvent(int, int)`.
 * 
 * Algorithm and Side Effects:
 * 1. Reads `nEventType` from `[esp+0x8]` and checks whether it equals `1` or `3`.
 * 2. For all other event codes, returns immediately (`ret 0x8`) with no side effects.
 * 3. For event codes `1` or `3`, offsets `this` by `+0x1248`, loads the subobject's vtable pointer, overwrites the stack slots in place with `(0x19, nEventType)`, and performs a tail jump via `jmp DWORD PTR [edx+0x18]`.
 * 
 * Compiler Codegen:
 * - Matching `__thiscall` signatures with two 32-bit stack parameters allow MSVC 7.1 `/O2` to emit a zero-frame virtual tail call across all 11 instructions.
 */

class CGuiControlDelegate {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void OnControlEvent(int nControlId, int nEventType);
};

class CGuiJournalPanel {
public:
    unsigned char m_pad0000[0x1248];
    CGuiControlDelegate m_controlDelegate;

    void ForwardControlEvent(int nControlId, int nEventType);
};

void CGuiJournalPanel::ForwardControlEvent(int nControlId, int nEventType) {
    if (nEventType == 1 || nEventType == 3) {
        m_controlDelegate.OnControlEvent(0x19, nEventType);
    }
}
