// Function: je_crt_00479b90
// Address:  0x00479b90 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:47:02.857Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00479b90
/*
 * Notes:
 * CRuntimeObject::SetSubObjectState (Engine_Runtime_CRT.cpp, VA 0x00479b90, 36 bytes) updates the 32-bit state field at offset +0x08 of an optional sub-object returned by virtual method slot 32 (+0x80), guarding the write with a null check.
 * 
 * Role & Subsystem:
 * Belongs to the Aurora engine runtime object hierarchy (`Engine_Runtime_CRT.cpp`). Encapsulates safe modification of a sub-object property when the sub-object may not be attached or initialized on the current object instance.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): pointer to the `CRuntimeObject` instance, preserved in `esi` across the virtual dispatches.
 * - `nValue` (`[esp+0x4]`, accessed at `[esp+0x8]` after `push esi`, callee-cleaned via `ret 0x4`): 32-bit integer value written to the sub-object.
 * - `+0x00`: vtable pointer; slot 32 (`+0x80`) is `virtual CRuntimeSubObject* GetSubObject()`.
 * - `CRuntimeSubObject::m_nStateValue` (+0x08): target 32-bit field updated when `GetSubObject()` returns non-null.
 * 
 * Algorithm & Side Effects:
 * 1. Saves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls `this->GetSubObject()` via `[vtable + 0x80]` and tests `eax` for null.
 * 3. If non-null, calls `this->GetSubObject()` a second time, loads `nValue` from `[esp+0x8]` into `ecx`, and stores it at `[eax+0x8]`.
 * 4. Restores `esi` and cleans the 4-byte stack argument (`ret 0x4`).
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. Because the source invokes `GetSubObject()` twice (`if (GetSubObject() != 0) GetSubObject()->m_nStateValue = nValue;`) without caching the pointer in a local, MSVC emits two virtual calls to `[vtable + 0x80]`.
 */

struct CRuntimeSubObject {
    unsigned char m_pad00[0x08];
    int m_nStateValue;
};

class CRuntimeObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual CRuntimeSubObject* GetSubObject();

    void SetSubObjectState(int nValue);
};

void CRuntimeObject::SetSubObjectState(int nValue) {
    if (GetSubObject() != 0) {
        GetSubObject()->m_nStateValue = nValue;
    }
}
