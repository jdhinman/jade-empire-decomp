// Function: je_game_00489310
// Address:  0x00489310 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:58:15.081Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00489310
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler in BioWare_GameLogic.cpp (sub_00489310). It pops a 32-bit object ID from the script VM stack, resolves the target CGameObject through the global object array, checks whether the object downcasts to a creature/actor subtype via vtable slot 6, reads a 32-bit integer property at offset +0x64c, and pushes that integer (or 0 if invalid) back onto the VM stack.
 * 
 * Struct Offsets & Callees:
 * - Global g_pApp (CGameApp*): +0x9c holds CVirtualMachine* m_pScriptVM; +0xa0 holds CGameObjectArray* m_pObjectArray.
 * - je_crt_00694ca0: CVirtualMachine::StackPopObject(uint32_t* pObjectId) (__thiscall, returns nonzero on success).
 * - je_game_00461950: CGameObjectArray::LookupInternal(const CObjectId* pObjectId) (__thiscall, returns CGameObject* or null).
 * - CGameObject vtable +0x18 (7th virtual slot, index 6): AsCreature() downcast returning CGameCreature* or null; field m_nField64c lies at CGameCreature+0x64c (int32_t).
 * - je_crt_00694940: CVirtualMachine::StackPushInteger(int32_t nValue) (__thiscall, returns nonzero on success).
 * 
 * ABI & MSVC .NET 2003 Codegen Notes:
 * - Uses __stdcall with two unused 32-bit VM dispatch arguments (nCommandId, nParameters), producing ret 0x8.
 * - Allocates an 8-byte local frame: objectId at -0x8 and the by-value CObjectId parameter copy at -0x4. Constructing CObjectId by value for the inline GetGameObject wrapper schedules the store to [esp+0xc] immediately before loading [eax+0xa0] into ecx.
 * - Initializing nResult = 0 before StackPopObject keeps edi pushed in the prologue while esi is shrink-wrapped into the lookup block.
 * - Calling pObject->AsCreature() twice (once in the null check, once to read +0x64c) reproduces the two consecutive virtual calls at +0x18.
 * - The ternary return (StackPushInteger(nResult) ? 0 : -99) lowers to the exact branchless neg/sbb/and 0x63/add -99 sequence.
 * 
 * Edge Cases & Error Codes:
 * - Returns -100 (0xffffff9c, VM stack underflow) immediately if StackPopObject fails.
 * - Pushes 0 if the object ID is missing from the object array or if AsCreature() returns null.
 * - Returns -99 (0xffffff9d, VM stack overflow) if StackPushInteger fails, or 0 on success.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_id;
    CObjectId(uint32_t id) : m_id(id) {}
};

struct CGameCreature {
    uint8_t pad_000[0x64c];
    int32_t m_nField64c;
};

struct CGameObject {
    virtual void VFunc0() = 0;
    virtual void VFunc1() = 0;
    virtual void VFunc2() = 0;
    virtual void VFunc3() = 0;
    virtual void VFunc4() = 0;
    virtual void VFunc5() = 0;
    virtual CGameCreature* AsCreature() = 0;
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pObjectId);
    int32_t StackPushInteger(int32_t nValue);
};

struct CGameObjectArray {
    CGameObject* LookupInternal(const CObjectId* pObjectId);
    CGameObject* GetGameObject(CObjectId objectId) {
        return LookupInternal(&objectId);
    }
};

struct CGameApp {
    uint8_t pad_000[0x9c];
    CVirtualMachine* m_pScriptVM;
    CGameObjectArray* m_pObjectArray;
};

extern CGameApp* g_pApp;

int32_t __stdcall sub_00489310(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pApp->m_pScriptVM;
    uint32_t objectId;
    int32_t nResult = 0;

    if (!pVM->StackPopObject(&objectId)) {
        return -100;
    }

    CGameObject* pObject = g_pApp->m_pObjectArray->GetGameObject(objectId);
    if (pObject != 0 && pObject->AsCreature() != 0) {
        nResult = pObject->AsCreature()->m_nField64c;
    }

    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
