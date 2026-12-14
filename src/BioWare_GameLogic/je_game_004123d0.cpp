// Function: je_game_004123d0
// Address:  0x004123d0 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:27:14.107Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004123d0
/*
 * Notes:
 * Role & Subsystem:
 * CGameObject::GetPosition (0x004123d0, 53 bytes, defined inline in c:\backup\bioware\jadepc\warriors\cgameobject.h line 227 / 0xE3, BioWare_GameLogic.cpp) returns a reference to the 3D world-space position vector of a CGameObject by querying its virtual positional-data sub-object.
 * 
 * Parameters & Struct Layout:
 * - this (CGameObject*, ECX): polymorphic Aurora/Odyssey game object whose vtable slot +0x74 (slot 29) is virtual CPositionalData* GetPositionalData().
 * - g_pExoBase (CExoBase* at 0x0076c588): global engine base singleton; offset +0x8 holds CExoDebug* m_pExoDebug, used to invoke CExoDebug::Assert(int nLine, const char* szFile, const char* szMessage) at 0x006531f0.
 * - CPositionalData: positional component returned by vtable slot +0x74; offset +0x4 holds Vector3 m_vPosition (12 bytes).
 * - Return value (const Vector3& in EAX): pointer/reference to GetPositionalData()->m_vPosition (`eax + 4`).
 * 
 * Algorithm & Edge Cases:
 * 1. Calls virtual GetPositionalData() (vtable +0x74).
 * 2. If the returned pointer is NULL, logs an assertion via g_pExoBase->m_pExoDebug->Assert(0xE3, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::GetPosition() Object does not have positional data").
 * 3. Calls virtual GetPositionalData() a second time and returns the address of m_vPosition at offset +0x4 (`add eax, 0x4`). Note that if Assert returns without aborting on a NULL positional component, the function returns 0x4.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (/O2) saves `this` in ESI and emits two separate virtual dispatches to vtable slot +0x74 (first using EAX for the vtable pointer with ECX already holding `this`, second reloading the vtable pointer into EDX and `this` into ECX after the Assert branch) because virtual calls cannot be CSE-merged across potential side effects.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CPositionalData {
    uint32_t m_nFlags;
    Vector3 m_vPosition;
};

class CGameObject {
public:
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void VSlot18();
    virtual void VSlot1C();
    virtual void VSlot20();
    virtual void VSlot24();
    virtual void VSlot28();
    virtual void VSlot2C();
    virtual void VSlot30();
    virtual void VSlot34();
    virtual void VSlot38();
    virtual void VSlot3C();
    virtual void VSlot40();
    virtual void VSlot44();
    virtual void VSlot48();
    virtual void VSlot4C();
    virtual void VSlot50();
    virtual void VSlot54();
    virtual void VSlot58();
    virtual void VSlot5C();
    virtual void VSlot60();
    virtual void VSlot64();
    virtual void VSlot68();
    virtual void VSlot6C();
    virtual void VSlot70();
    virtual CPositionalData* GetPositionalData();

    const Vector3& GetPosition();
};

const Vector3& CGameObject::GetPosition() {
    if (GetPositionalData() == 0) {
        g_pExoBase->m_pExoDebug->Assert(
            0xE3,
            "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
            "CGameObject::GetPosition() Object does not have positional data"
        );
    }
    return GetPositionalData()->m_vPosition;
}
