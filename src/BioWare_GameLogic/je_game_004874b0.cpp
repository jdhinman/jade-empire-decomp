// Function: je_game_004874b0
// Address:  0x004874b0 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:28:45.745Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004874b0
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler in BioWare_GameLogic.cpp (sub_004874b0) that pops a target object ID from the script VM stack, resolves the game object, checks whether it is a creature whose 32-bit state flag at offset +0x4d8 is non-zero, and pushes a boolean integer result (1 if set, 0 otherwise) back onto the VM stack.
 * 
 * Struct offsets and vtable layout:
 * - Global app manager pointer g_pAppManager: offset +0x9c holds CVirtualMachine* (m_pVirtualMachine) and offset +0xa0 holds CGameObjectArray* (m_pObjectArray).
 * - CGameObject vtable slot +0x18 (index 6): virtual CCreature* AsCreature(), invoked twice in sequence (first as a non-null type guard, then again to dereference the creature pointer).
 * - CCreature offset +0x4d8: 32-bit integer flag (DWORD) tested against 0.
 * 
 * ABI and codegen rationale:
 * - Uses __stdcall with 2 unused 32-bit stack parameters (nCommandId, nParameters; ret 0x8) matching BioWare VM command dispatchers, with an 8-byte local frame for oidObject ([esp+0x8]) and oidLookup ([esp+0xc]).
 * - Callees are __thiscall member functions: CVirtualMachine::StackPopObject (je_crt_00694ca0), CGameObjectArray::GetGameObject (je_game_00461950), and CVirtualMachine::StackPushInteger (je_crt_00694940).
 * - Declaring bResult = 0 prior to StackPopObject places xor ebx,ebx before the first call, while copying oidObject to oidLookup and caching g_pAppManager->m_pObjectArray in a local before GetGameObject(&oidLookup) reproduces the exact mov eax,ds:<addr> scheduling and eax/edx vtable register allocation.
 * - The ternary return (pVM->StackPushInteger(bResult) ? 0 : -99) lowers to branchless neg/sbb/and 0x63/add -99.
 * 
 * Edge cases and error codes:
 * - Returns -100 (0xffffff9c) immediately on StackPopObject underflow without touching the object array or pushing a result.
 * - If the object ID is invalid (GetGameObject returns null), the object is not a creature (AsCreature returns null), or creature+0x4d8 is 0, pushes 0.
 * - Returns -99 (0xffffff9d) if StackPushInteger fails (stack overflow), or 0 on success.
 */

#include "je_common.h"

struct CCreature {
    uint8_t m_pad00[0x4d8];
    int32_t m_nStateFlag;
};

struct CGameObject {
    virtual void VFunc0() = 0;
    virtual void VFunc4() = 0;
    virtual void VFunc8() = 0;
    virtual void VFuncC() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual CCreature* AsCreature() = 0;
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pObjectId);
    int32_t StackPushInteger(int32_t nValue);
};

struct CGameObjectArray {
    CGameObject* GetGameObject(uint32_t* pOid);
};

struct CGameApp {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CGameApp* g_pAppManager;

int32_t __stdcall sub_004874b0(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int32_t bResult = 0;
    uint32_t oidObject;
    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }
    uint32_t oidLookup = oidObject;
    CGameObjectArray* pArray = g_pAppManager->m_pObjectArray;
    CGameObject* pObject = pArray->GetGameObject(&oidLookup);
    if (pObject != 0 && pObject->AsCreature() != 0 && pObject->AsCreature()->m_nStateFlag != 0) {
        bResult = 1;
    }
    return pVM->StackPushInteger(bResult) ? 0 : -99;
}
