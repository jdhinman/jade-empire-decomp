// Function: je_crt_0057b270
// Address:  0x0057b270 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:08:15.972Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057b270
/*
 * Notes:
 * Role & Subsystem:
 * Conditional virtual-dispatch forwarding method (`CRuntimeController::ForwardEvent`) in `Engine_Runtime_CRT.cpp` that forwards a non-null event payload to an embedded polymorphic subobject at `this + 0xC74` via vtable slot 6 (`+0x18`) with constant event code `0x19` (25).
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, callee cleans 8 bytes via `ret 0x8`): pointer to `CRuntimeController`.
 * - `nUnused` (`[esp+0x4]`, `uint32_t`): incoming first argument (overwritten in-place with `0x19` for the tail call).
 * - `pEventData` (`[esp+0x8]`, `void*`): incoming payload pointer; if `NULL`, the method returns immediately.
 * - `this + 0xC74`: `m_subHandler` (`CRuntimeSubHandler`), embedded polymorphic member (or secondary virtual base subobject) whose vtable pointer sits at `[this + 0xC74]`.
 * - `m_subHandler` vtable `+0x18` (slot 6): `void OnDispatch(int32_t nEventCode, void* pEventData)`.
 * 
 * Algorithm & Side Effects:
 * Tests `pEventData != NULL`. If non-null, adjusts `this` to `&m_subHandler` (`this + 0xC74`), overwrites the stack argument slots with `(0x19, pEventData)`, and tail-calls `m_subHandler.OnDispatch(0x19, pEventData)` via `jmp DWORD PTR [edx + 0x18]`. If `pEventData == NULL`, returns cleanly with no side effects.
 * 
 * Edge Cases & Invariants:
 * Null-safe when `pEventData == NULL`. Because `m_subHandler` is embedded at a fixed offset (`+0xC74`), no extra null check on `&m_subHandler` is required; assumes `m_subHandler`'s vtable pointer is validly initialized.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), calling `OnDispatch` through a `CRuntimeSubHandler*` pointer preserves virtual dispatch rather than devirtualizing, and because both functions share the identical 2-argument `__thiscall` stack signature (`ret 0x8`), MSVC reuses the caller's argument slots (`mov [esp+0x8], eax; mov [esp+0x4], 0x19`) and emits an indirect tail jump `jmp DWORD PTR [edx+0x18]`.
 */

#include "je_common.h"

class CRuntimeSubHandler {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnDispatch(int32_t nEventCode, void* pEventData); // +0x18 (slot 6)
};

class CRuntimeController {
public:
    unsigned char m_aHeader[0xC74];
    CRuntimeSubHandler m_subHandler;

    void ForwardEvent(uint32_t nUnused, void* pEventData);
};

void CRuntimeController::ForwardEvent(uint32_t nUnused, void* pEventData) {
    (void)nUnused;
    if (pEventData) {
        CRuntimeSubHandler* pSub = &m_subHandler;
        pSub->OnDispatch(0x19, pEventData);
    }
}
