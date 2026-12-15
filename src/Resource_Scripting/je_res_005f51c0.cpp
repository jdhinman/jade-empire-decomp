// Function: je_res_005f51c0
// Address:  0x005f51c0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:52:16.237Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f51c0
/*
 * Notes:
 * CScriptResourceHolder::EnsureValidResource (Resource_Scripting.cpp, VA 0x005f51c0, 76 bytes) ensures that the holder's reference-counted resource pointer at offset +0x3C is allocated and valid, replacing it if null or invalidated, then resets and registers the resource. Called from rendering/scripting routines at 0x005ced70, 0x005e84a0, 0x005f8960, and 0x006323f0, this __thiscall method takes no stack arguments (this in ECX).
 * 
 * Struct layout and callees:
 * - CScriptResourceHolder (+0x3C): CScriptResource* m_pResource.
 * - CScriptResource vtable (+0x2C): virtual bool IsInvalid() — returns non-zero in AL if the resource must be replaced.
 * - CScriptResource vtable (+0xDC): virtual void Reset() — prepares/resets the active resource before registration.
 * - ReleaseResourceRef (VA 0x00599690, __cdecl): decrements the reference count on the outgoing CScriptResource*.
 * - CreateScriptResource (VA 0x0059cb30, __cdecl): allocates and returns a new CScriptResource*.
 * - AddResourceRef (VA 0x00599680, __cdecl): increments the reference count on the newly created CScriptResource*.
 * - RegisterScriptResource (VA 0x00599660, __cdecl): registers the active CScriptResource* with the subsystem.
 * 
 * Algorithm & compiler codegen:
 * The method caches m_pResource in a local pointer pRes (allocated to EDI by MSVC 7.1 /O2). If pRes is null or pRes->IsInvalid() returns true, it releases the old reference when pRes is non-null, allocates a fresh resource via CreateScriptResource(), calls AddResourceRef(), and stores it into m_pResource. Finally it reloads m_pResource to invoke vtable +0xDC and passes m_pResource to RegisterScriptResource(). Caching m_pResource in pRes allows MSVC to thread the null branch directly to CreateScriptResource() and keep EDI live across the check and release, matching all 30 instructions exactly.
 */

#include "je_common.h"

class CScriptResource {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual bool IsInvalid();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7C();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8C();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9C();
    virtual void SlotA0();
    virtual void SlotA4();
    virtual void SlotA8();
    virtual void SlotAC();
    virtual void SlotB0();
    virtual void SlotB4();
    virtual void SlotB8();
    virtual void SlotBC();
    virtual void SlotC0();
    virtual void SlotC4();
    virtual void SlotC8();
    virtual void SlotCC();
    virtual void SlotD0();
    virtual void SlotD4();
    virtual void SlotD8();
    virtual void Reset();
};

extern "C" {
    void __cdecl ReleaseResourceRef(CScriptResource* pRes);
    void __cdecl AddResourceRef(CScriptResource* pRes);
    CScriptResource* __cdecl CreateScriptResource();
    void __cdecl RegisterScriptResource(CScriptResource* pRes);
}

class CScriptResourceHolder {
public:
    uint8_t m_pad00[0x3C];
    CScriptResource* m_pResource;

    void EnsureValidResource();
};

void CScriptResourceHolder::EnsureValidResource() {
    CScriptResource* pRes = m_pResource;
    if (pRes == 0 || pRes->IsInvalid()) {
        if (pRes != 0) {
            ReleaseResourceRef(pRes);
        }
        pRes = CreateScriptResource();
        AddResourceRef(pRes);
        m_pResource = pRes;
    }
    m_pResource->Reset();
    RegisterScriptResource(m_pResource);
}
