// Function: je_crt_004d8f10
// Address:  0x004d8f10 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:01:18.145Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8f10
/*
 * Notes:
 * Role & Subsystem:
 * CRuntimeEntity::HasValidSubHandle (Engine_Runtime_CRT.cpp) checks whether the entity's virtual component and its nested sub-component are both non-null and hold a valid (non-sentinel) 32-bit handle.
 * 
 * Parameters & Struct Layout:
 * Uses __thiscall with the entity pointer in ECX and zero stack parameters (plain ret). Key vtable and struct offsets:
 * - vtable +0x7C (slot 31): virtual CEntityComponent* GetComponent().
 * - CEntityComponent +0x74 (CSubComponent* m_pSubComponent): pointer to the nested sub-component object.
 * - CSubComponent +0x2C (int32_t m_nHandle): 32-bit handle where -1 (0xFFFFFFFF) represents an invalid/unassigned handle.
 * 
 * Algorithm & Side Effects:
 * Read-only predicate returning a 32-bit boolean (int32_t: 1 if valid, 0 otherwise). Calls GetComponent(); if non-null, calls GetComponent() a second time to read m_pSubComponent (+0x74). If m_pSubComponent is non-null, returns (m_pSubComponent->m_nHandle != -1); otherwise returns 0.
 * 
 * Edge Cases & Invariants:
 * Safely guards against null returns from GetComponent() and null m_pSubComponent pointers before dereferencing +0x2C.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, preserving `this` in ESI across the two virtual calls to [vtable+0x7C], the compiler emits two null-check branches to a shared `xor eax, eax; pop esi; ret` failure tail and lowers the `!= -1` comparison to `xor ecx, ecx; cmp [eax+0x2C], -1; pop esi; setne cl; mov eax, ecx; ret` in 43 bytes.
 */

#include "je_common.h"

struct CSubComponent {
    unsigned char m_pad00[0x2C];
    int32_t m_nHandle;
};

struct CEntityComponent {
    unsigned char m_pad00[0x74];
    CSubComponent* m_pSubComponent;
};

class CRuntimeEntity {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual CEntityComponent* GetComponent() = 0;

    int32_t HasValidSubHandle();
};

int32_t CRuntimeEntity::HasValidSubHandle() {
    if (GetComponent() != 0) {
        CSubComponent* pSub = GetComponent()->m_pSubComponent;
        if (pSub != 0) {
            return pSub->m_nHandle != -1;
        }
    }
    return 0;
}
