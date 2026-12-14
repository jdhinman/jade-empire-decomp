// Function: je_crt_0052d600
// Address:  0x0052d600 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:50:04.107Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052d600
/*
 * Notes:
 * CGuiDialogPanel::ActivateEmbeddedControl activates an embedded polymorphic child control at offset 0xD4 and notifies the owning panel of its state change via virtual dispatch.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`CGuiDialogPanel*`, passed in ECX): polymorphic container/panel object whose vtable pointer sits at `this + 0x00`.
 * - `this + 0x00` (vtable slot 2, offset `0x08`): `virtual void NotifyChildState(CGuiChildControl* pChild, int bActive)` — receives the address of the embedded control and the activation flag `1`.
 * - `this + 0xD4` (`CGuiChildControl m_embeddedControl`): embedded polymorphic sub-object with its own vtable pointer at `this + 0xD4`.
 * - `m_embeddedControl` vtable slot 13 (offset `0x34`): `virtual void SetEnabled(int bEnabled)` — invoked with argument `1`.
 * 
 * Algorithm and side effects:
 * 1. Computes the address of the embedded sub-object `lea edi, [esi + 0xD4]` while reading its vtable pointer from `[esi + 0xD4]`.
 * 2. Calls `m_embeddedControl.SetEnabled(1)` through virtual table slot `+0x34` with `ecx = &m_embeddedControl`.
 * 3. Reloads the outer object's vtable pointer from `[esi]` and invokes `this->NotifyChildState(&m_embeddedControl, 1)` through slot `+0x08` with `ecx = this`.
 * 
 * Edge cases and invariants:
 * - Both `this` and `m_embeddedControl` must have valid vtable pointers initialized before this method is called (never called during base-class destruction after vtable teardown).
 * - The outer vtable pointer is reloaded after the first virtual call because the compiler cannot assume `SetEnabled` does not mutate `*this`.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2` preserves `this` in `esi` and `&m_embeddedControl` in `edi`, scheduling `mov eax, [esi+0xD4]` before `push edi; lea edi, [esi+0xD4]` and issuing both indirect virtual calls without allocating a stack frame (36 bytes, 16 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

class CGuiChildControl {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void SetEnabled(int bEnabled);
};

class CGuiDialogPanel {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void NotifyChildState(CGuiChildControl* pChild, int bActive);

    uint8_t m_pad004[0xD0];
    CGuiChildControl m_embeddedControl;

    void ActivateEmbeddedControl();
};

void CGuiDialogPanel::ActivateEmbeddedControl() {
    m_embeddedControl.SetEnabled(1);
    NotifyChildState(&m_embeddedControl, 1);
}
