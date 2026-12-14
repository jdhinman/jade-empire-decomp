// Function: je_crt_0045bf90
// Address:  0x0045bf90 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:01:13.856Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045bf90
/*
 * Notes:
 * Function Role & Subsystem:
 * CEntityProxy::GetLinkedTargetId retrieves the 32-bit object/target identifier stored at offset `+0x54` of the entity returned by virtual method slot `+0x7C` (`GetLinkedEntity`), returning `0xFFFFFFFF` (`OBJECT_INVALID`) if no linked entity is currently present.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `__thiscall`, 0 stack args): Pointer to a polymorphic `CEntityProxy` object whose vtable slot 31 (`+0x7C`) implements `CGameEntity* GetLinkedEntity()`.
 * - `CGameEntity` (returned by `GetLinkedEntity()`): Offset `+0x54` holds `m_oidTarget`, a 4-byte `CObjectId` wrapper struct with an inline `operator=` containing a `this != &rOther` self-assignment guard.
 * - Returns `uint32_t` in `eax`: The linked entity's target identifier, or `0xFFFFFFFF` (`-1`) when `GetLinkedEntity()` returns null.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `this->GetLinkedEntity()` via vtable offset `+0x7C`.
 * 2. If null, returns `0xFFFFFFFF` (`or eax, 0xffffffff`).
 * 3. Otherwise calls `this->GetLinkedEntity()` a second time (the virtual call is not CSE'd across the call boundary), reads `m_oidTarget` at `[eax+0x54]` by assigning it into a local `CObjectId` temporary via `operator=`, and returns the resulting `uint32_t` identifier.
 * 
 * Edge Cases & Invariants:
 * Safely returns `0xFFFFFFFF` when the first `GetLinkedEntity()` call returns null. Assumes the second virtual call to `GetLinkedEntity()` also returns a valid non-null `CGameEntity*` pointer.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC .NET 2003 `/O2 /Oy` (`__thiscall`, plain `ret`). Because `CObjectId::operator=` checks `if (this != &rOther)` before copying `m_nId`, MSVC reserves a 4-byte stack slot (`push ecx`) for the local `CObjectId` temporary, computes `lea ecx, [esp+0x4]`, compares it against `eax + 0x54`, and emits two separate epilogues (`mov eax, [eax]` on the non-equal branch and `mov eax, [esp+0x4]` on the self-assignment branch), plus a third epilogue (`or eax, 0xffffffff`) for the null-entity path.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;

    CObjectId& operator=(const CObjectId& rOther) {
        if (this != &rOther) {
            m_nId = rOther.m_nId;
        }
        return *this;
    }
};

struct CGameEntity {
    unsigned char m_pad00[0x54];
    CObjectId m_oidTarget;
};

class CEntityProxy {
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
    virtual CGameEntity* GetLinkedEntity();

    uint32_t GetLinkedTargetId();
};

uint32_t CEntityProxy::GetLinkedTargetId() {
    if (GetLinkedEntity() != 0) {
        CObjectId oidResult;
        oidResult = GetLinkedEntity()->m_oidTarget;
        return oidResult.m_nId;
    }
    return 0xFFFFFFFFu;
}
