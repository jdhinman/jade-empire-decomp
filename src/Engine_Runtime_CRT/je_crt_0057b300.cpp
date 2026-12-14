// Function: je_crt_0057b300
// Address:  0x0057b300 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:09:07.272Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057b300
/*
 * Notes:
 * Role & Subsystem:
 * `CGuiScreenController::OnScreenCallback` (VA 0x0057b300, 38 bytes) in `Engine_Runtime_CRT.cpp`. Null-guarded event forwarding callback that delegates non-null payloads to an embedded `CGuiEventSink` subobject at offset `+0xc74`, dispatching message ID `0x2f` (47) via virtual slot 6 (`+0x18`).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CGuiScreenController*`): Owning screen/panel controller object.
 * - `nEventCode` (`[esp+0x4]`, `uint32_t`): Incoming callback code (overwritten with `0x2f` in the tail-call frame).
 * - `pPayload` (`[esp+0x8]`, `void*`): Nullable event payload pointer; if `NULL`, the callback returns immediately without dispatching.
 * - `this + 0xc74` (`m_eventSink`, `CGuiEventSink`): Embedded polymorphic event sink whose vtable slot 6 (`+0x18`) is `DispatchGuiMessage(uint32_t, void*)`.
 * 
 * Algorithm & Side Effects:
 * - Tests `pPayload != NULL`. If null, returns immediately via `ret 0x8`.
 * - Otherwise adjusts `ecx` to `&this->m_eventSink` (`this + 0xc74`), sets arguments to `(0x2f, pPayload)`, and performs a virtual tail-call (`jmp DWORD PTR [edx+0x18]`).
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, callee cleans 8 bytes).
 * - Because both the caller and callee are `__thiscall` with 2 stack arguments (8 bytes), MSVC 7.1 applies sibling tail-call optimization, rewriting `[esp+0x4]` and `[esp+0x8]` in place and jumping directly through `[edx+0x18]`.
 */

#include "je_common.h"

class CGuiEventSink {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void DispatchGuiMessage(uint32_t nMessageId, void* pPayload); // +0x18 (slot 6)
};

class CGuiScreenController {
public:
    uint8_t m_pad00[0xc74];
    CGuiEventSink m_eventSink;

    void OnScreenCallback(uint32_t nEventCode, void* pPayload);
};

void CGuiScreenController::OnScreenCallback(uint32_t nEventCode, void* pPayload) {
    if (pPayload) {
        m_eventSink.DispatchGuiMessage(0x2f, pPayload);
    }
}
