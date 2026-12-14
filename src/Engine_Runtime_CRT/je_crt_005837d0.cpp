// Function: je_crt_005837d0
// Address:  0x005837d0 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:09:39.509Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005837d0
/*
 * Notes:
 * Function Role & Subsystem:
 * CGuiPanelWithControls::OnChildControlEvent is a child-control event dispatcher on a Jade Empire: Special Edition UI panel containing three consecutive embedded `CGuiControl` subobjects (stride `0x54C` bytes). When an event originates from a control other than the first two embedded controls, it forwards message ID `0x2E` along with the event parameter to the third embedded control via virtual dispatch.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `__thiscall`, 2 stack args, `ret 0x8`): Pointer to the `CGuiPanelWithControls` panel instance.
 * - `pSender` (`[esp+0x4]`, `CGuiControl*`): Pointer to the control that raised the event.
 * - `nParam` (`[esp+0x8]`, `uint32_t`): Event parameter forwarded unchanged to the target control.
 * - Embedded `CGuiControl` instances (size `0x54C` bytes each = 4-byte vptr + `0x548` bytes payload):
 *   - `m_ctrlFirst` at `this + 0xBEC`
 *   - `m_ctrlSecond` at `this + 0x1138`
 *   - `m_ctrlThird` at `this + 0x1684` (virtual slot 6 at vtable `+0x18`: `SendControlMessage(uint32_t, uint32_t)`).
 * 
 * Algorithm & Side Effects:
 * 1. Compares `pSender` against `&m_ctrlFirst` (`this + 0xBEC`). If equal, returns immediately.
 * 2. Compares `pSender` against `&m_ctrlSecond` (`this + 0x1138`). If equal, returns immediately.
 * 3. Otherwise dispatches `(&m_ctrlThird)->SendControlMessage(0x2E, nParam)` through `m_ctrlThird`'s vtable slot `+0x18`.
 * 
 * Edge Cases & Invariants:
 * Ignores events originating from `m_ctrlFirst` or `m_ctrlSecond` to avoid feedback loops or redundant forwarding. Because `nParam` is already at `[esp+0x8]`, overwriting `[esp+0x4]` with `0x2E` allows a zero-overhead tail-call jump.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC .NET 2003 `/O2 /Oy` (`__thiscall`, `ret 0x8`). Calling `SendControlMessage` through a `CGuiControl*` pointer (`pTarget = &m_ctrlThird`) prevents C++ devirtualization, producing `mov eax, [ecx+0x1684]; add ecx, 0x1684; mov DWORD PTR [esp+0x4], 0x2e; jmp DWORD PTR [eax+0x18]` as a tail call with no frame setup or callee-saved registers.
 */

#include "je_common.h"

class CGuiControl {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void SendControlMessage(uint32_t nMessageId, uint32_t nParam);

    unsigned char m_data[0x548];
};

class CGuiPanelWithControls {
public:
    unsigned char m_pad000[0xBEC];
    CGuiControl m_ctrlFirst;
    CGuiControl m_ctrlSecond;
    CGuiControl m_ctrlThird;

    void OnChildControlEvent(CGuiControl* pSender, uint32_t nParam);
};

void CGuiPanelWithControls::OnChildControlEvent(CGuiControl* pSender, uint32_t nParam) {
    if (pSender != &m_ctrlFirst && pSender != &m_ctrlSecond) {
        CGuiControl* pTarget = &m_ctrlThird;
        pTarget->SendControlMessage(0x2E, nParam);
    }
}
