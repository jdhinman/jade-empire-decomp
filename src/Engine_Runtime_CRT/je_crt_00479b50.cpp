// Function: je_crt_00479b50
// Address:  0x00479b50 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:13:44.855Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00479b50
/*
 * Notes:
 * Role & Subsystem:
 * CGameEntity::AttachVisualEffect (VA 0x00479b50, 51 bytes, __thiscall) is a forwarding helper in Engine_Runtime_CRT.cpp (called from gameplay routine 0x0047d5d0) that checks whether the entity has an active visual component via vtable slot 32 (+0x80) and, if present, delegates the three-argument effect attachment call to CVisualComponent::AttachEffect (VA 0x004e0d90).
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> ESI): CGameEntity pointer.
 *   - vtable +0x80 (slot 32): `virtual CVisualComponent* GetVisualComponent()`.
 * - pContext ([esp+0x8] after `push esi`, CEffectContext*): effect context pointer forwarded as the first argument to 0x004e0d90 (which inspects `[pContext+0xec]`).
 * - nSlot ([esp+0xC], int32_t): second argument forwarded to AttachEffect.
 * - nFlags ([esp+0x10], int32_t): third argument forwarded to AttachEffect. Callee cleans 12 bytes (`ret 0xc`).
 * - Callee CVisualComponent::AttachEffect (VA 0x004e0d90, __thiscall): attaches/applies the effect on the visual component returned by the second virtual getter call.
 * 
 * Algorithm & Edge Cases:
 * 1. Calls `this->GetVisualComponent()` via vtable +0x80; if it returns null, returns immediately without modifying state.
 * 2. If non-null, pushes `(nFlags, nSlot, pContext)` onto the stack, calls `this->GetVisualComponent()` a second time to obtain `this` in EAX -> ECX, and invokes `AttachEffect(pContext, nSlot, nFlags)`.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) preserves `this` in ESI across both virtual calls, loads all three stack arguments into ECX/EDX/EAX before pushing them, and interleaves the vtable reload (`mov edx, [esi]`) between the pushes so `call DWORD PTR [edx+0x80]` immediately precedes `mov ecx, eax; call 0x4e0d90`, matching all 19/19 instructions cleanly.
 */

#include "je_common.h"

class CEffectContext;

class CVisualComponent {
public:
    void AttachEffect(CEffectContext* pContext, int32_t nSlot, int32_t nFlags);
};

class CGameEntity {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual CVisualComponent* GetVisualComponent();

    void AttachVisualEffect(CEffectContext* pContext, int32_t nSlot, int32_t nFlags);
};

void CGameEntity::AttachVisualEffect(CEffectContext* pContext, int32_t nSlot, int32_t nFlags) {
    if (GetVisualComponent() != 0) {
        GetVisualComponent()->AttachEffect(pContext, nSlot, nFlags);
    }
}
