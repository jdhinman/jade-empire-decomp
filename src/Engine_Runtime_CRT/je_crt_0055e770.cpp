// Function: je_crt_0055e770
// Address:  0x0055e770 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:56:57.021Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055e770
/*
 * Notes:
 * CGuiPanel::ForwardGuiEvent (VA 0x0055e770, 56 bytes) is a GUI panel event callback that forwards an incoming two-argument notification as event code 0x1a (26) to the active event handler registered on the host context's GUI subsystem.
 * 
 * Calling convention and layout: __thiscall with this in ECX and two 32-bit stack parameters (nSourceEvent at [esp+4] and nParam at [esp+8], callee-cleaned via ret 0x8). The panel stores its CGuiHost* pointer m_pGuiHost at offset +0x28. Invoking CGuiHost::GetContext (vtable slot 0, offset +0x00) yields a CGuiContext* whose CGuiSubSystem* member m_pSubSystem resides at offset +0x8c; the target CGuiEventHandler* pointer m_pEventHandler sits at subsystem offset +0x58.
 * 
 * Algorithm and side effects:
 * 1. Calls m_pGuiHost->GetContext() and tests whether m_pSubSystem->m_pEventHandler (+0x58) is non-null.
 * 2. If null, returns immediately (ret 0x8).
 * 3. If non-null, calls m_pGuiHost->GetContext() a second time to re-fetch m_pEventHandler, replaces the first stack parameter with event ID 0x1a while preserving nParam in the second stack slot, and dispatches CGuiEventHandler::HandleGuiEvent(0x1a, nParam) via virtual slot 6 (vtable offset +0x18).
 * 
 * Edge cases and codegen: m_pGuiHost, the returned context, and m_pSubSystem are assumed non-null; only m_pEventHandler is checked. Under MSVC 7.1 /O2, the final virtual call is optimized into a sibcall tail jump (pop esi; mov [esp+4], 0x1a; jmp [edx+0x18]) reusing the caller's stack frame and ret 0x8 cleanup.
 */

class CGuiEventHandler {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void HandleGuiEvent(int nEventId, int nParam);
};

class CGuiSubSystem {
public:
    unsigned char m_pad00[0x58];
    CGuiEventHandler* m_pEventHandler;   // +0x58
};

class CGuiContext {
public:
    unsigned char m_pad00[0x8c];
    CGuiSubSystem* m_pSubSystem;         // +0x8c
};

class CGuiHost {
public:
    virtual CGuiContext* GetContext();
};

class CGuiPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiHost* m_pGuiHost;                // +0x28

    void ForwardGuiEvent(int nSourceEvent, int nParam);
};

void CGuiPanel::ForwardGuiEvent(int nSourceEvent, int nParam) {
    if (m_pGuiHost->GetContext()->m_pSubSystem->m_pEventHandler != 0) {
        m_pGuiHost->GetContext()->m_pSubSystem->m_pEventHandler->HandleGuiEvent(0x1a, nParam);
    }
}
