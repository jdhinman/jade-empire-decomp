// Function: je_crt_0055d5d0
// Address:  0x0055d5d0 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:16:36.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055d5d0
/*
 * Notes:
 * CGuiPanelHandler::ForwardControlEvent (VA 0x0055d5d0, 44 bytes) is a __thiscall event-forwarding callback in `Engine_Runtime_CRT.cpp` that filters UI control notifications by event type and dispatches matching events to an embedded polymorphic subobject at offset 0x4c4.
 * 
 * Parameters and Layout:
 * - `this` (ECX): Pointer to the owning GUI panel handler (`CGuiPanelHandler`).
 * - `nControlId` (`[esp+0x4]`): Original incoming control identifier, ignored and overwritten with `0x2f` (47) on forwarding.
 * - `nEventType` (`[esp+0x8]`): Event code; only values `1` and `3` are forwarded. Both arguments are cleaned by the callee (`ret 0x8`).
 * - `this + 0x4c4`: Embedded polymorphic subobject (`CGuiControlDelegate`) whose vtable slot 6 (offset `0x18`) implements `OnControlEvent(int, int)`.
 * 
 * Algorithm and Side Effects:
 * 1. Reads `nEventType` from `[esp+0x8]` and compares it against `1` and `3`.
 * 2. For any other event code, returns immediately (`ret 0x8`) with no side effects.
 * 3. For event codes `1` or `3`, adjusts `this` by `+0x4c4`, loads the subobject's vtable pointer, overwrites the two stack argument slots in place with `(0x2f, nEventType)`, and performs a sibling tail jump (`jmp DWORD PTR [edx+0x18]`).
 * 
 * Compiler Codegen:
 * - Because the callee has the identical `__thiscall` two-argument stack layout (`ret 0x8`), MSVC 7.1 `/O2` optimizes the virtual call into a zero-frame tail jump, matching all 11 instructions exactly.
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

class CGuiPanelHandler {
public:
    unsigned char m_pad0000[0x4c4];
    CGuiControlDelegate m_controlDelegate;

    void ForwardControlEvent(int nControlId, int nEventType);
};

void CGuiPanelHandler::ForwardControlEvent(int nControlId, int nEventType) {
    if (nEventType == 1 || nEventType == 3) {
        m_controlDelegate.OnControlEvent(0x2f, nEventType);
    }
}
