// Function: je_game_004d8120
// Address:  0x004d8120 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:57:15.434Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d8120
/*
 * Notes:
 * Purpose: CGameObject::sub_004d8120 (VA 0x004d8120, 91 bytes, BioWare_GameLogic.cpp) refreshes or binds back-pointers from six child/associated sub-objects back to `this`. Vtable & Struct Offsets: The function invokes six parameterless virtual getters in sequence at vtable offsets 0x74 (slot 29), 0x78 (slot 30), 0x7c (slot 31), 0x80 (slot 32), 0x84 (slot 33), and 0x88 (slot 34). The first five calls return pointers to sub-objects whose owner/parent field resides at offset 0x00, while the sixth call (slot 34, +0x88) returns a pointer to a sub-object whose owner/parent field resides at offset 0x30. ABI & Codegen Rationale: Declared as a non-static member function (`__thiscall` with `this` passed in ECX, 0 stack args, returning `void`). MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-) preserves `this` in ESI across the six virtual calls, alternates EAX and EDX when loading the vtable pointer, and restores ECX from ESI before calls 2-6. Edge Cases: Each virtual getter result is null-checked (`test eax, eax` / `je`) prior to dereferencing and writing `this`, safely skipping absent or unallocated sub-components without crashing.
 */

#include "je_common.h"

struct CSubObject {
    void* m_pOwner;
};

struct CSubObjectEx {
    uint8_t m_pad[0x30];
    void* m_pOwner;
};

class CGameObject {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot01() = 0;
    virtual void VSlot02() = 0;
    virtual void VSlot03() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot05() = 0;
    virtual void VSlot06() = 0;
    virtual void VSlot07() = 0;
    virtual void VSlot08() = 0;
    virtual void VSlot09() = 0;
    virtual void VSlot10() = 0;
    virtual void VSlot11() = 0;
    virtual void VSlot12() = 0;
    virtual void VSlot13() = 0;
    virtual void VSlot14() = 0;
    virtual void VSlot15() = 0;
    virtual void VSlot16() = 0;
    virtual void VSlot17() = 0;
    virtual void VSlot18() = 0;
    virtual void VSlot19() = 0;
    virtual void VSlot20() = 0;
    virtual void VSlot21() = 0;
    virtual void VSlot22() = 0;
    virtual void VSlot23() = 0;
    virtual void VSlot24() = 0;
    virtual void VSlot25() = 0;
    virtual void VSlot26() = 0;
    virtual void VSlot27() = 0;
    virtual void VSlot28() = 0;
    virtual CSubObject* GetSubObjectA() = 0;
    virtual CSubObject* GetSubObjectB() = 0;
    virtual CSubObject* GetSubObjectC() = 0;
    virtual CSubObject* GetSubObjectD() = 0;
    virtual CSubObject* GetSubObjectE() = 0;
    virtual CSubObjectEx* GetSubObjectF() = 0;

    void sub_004d8120();
};

void CGameObject::sub_004d8120() {
    if (CSubObject* pA = GetSubObjectA()) {
        pA->m_pOwner = this;
    }
    if (CSubObject* pB = GetSubObjectB()) {
        pB->m_pOwner = this;
    }
    if (CSubObject* pC = GetSubObjectC()) {
        pC->m_pOwner = this;
    }
    if (CSubObject* pD = GetSubObjectD()) {
        pD->m_pOwner = this;
    }
    if (CSubObject* pE = GetSubObjectE()) {
        pE->m_pOwner = this;
    }
    if (CSubObjectEx* pF = GetSubObjectF()) {
        pF->m_pOwner = this;
    }
}
