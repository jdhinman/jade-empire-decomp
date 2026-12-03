// Function: je_game_00484490
// Address:  0x00484490 (138 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:59:23.764Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484490
/*
 * Notes:
 * NWScript virtual machine command handler in BioWare_GameLogic.cpp that reads an object ID from the VM stack, queries an integer stat/property on the referenced creature, and pushes the result back onto the VM stack.
 * 
 * Struct offsets & vtables:
 * - Global BioAppManager pointer (g_pAppManager): +0x9c is BioVirtualMachine* (m_pVirtualMachine), +0xa0 is BioObjectArray* (m_pObjectArray).
 * - BioGameObject vtable +0x18 (slot 6): virtual BioCreature* AsBioCreature() downcast check, invoked twice (once for null check and once to obtain the creature pointer for the getter call).
 * 
 * Callees:
 * - je_crt_00694ca0: BioVirtualMachine::StackPopObject(uint32_t*) (thiscall)
 * - je_game_00461950: BioObjectArray::GetGameObject(const int32_t&) (thiscall)
 * - je_game_0047a0a0: BioCreature::GetCreatureStat() (thiscall returning int32_t)
 * - je_crt_00694940: BioVirtualMachine::StackPushInteger(int32_t) (thiscall)
 * 
 * ABI & codegen notes:
 * - Callee-cleanup __stdcall taking two unused 32-bit stack arguments (commandId, paramCount; ret 0x8) with an 8-byte stack frame: [esp+0x8] holds the popped uint32_t object ID and [esp+0xc] ([esp+0x10] after shrink-wrapped push esi) holds the implicit const int32_t& temporary passed to GetGameObject.
 * - Accessing m_pObjectArray through an inline BioAppManager::GetObjectArray() getter causes MSVC .NET 2003 (/O2 /Oy) to load g_pAppManager into eax and schedule the temporary copy before push esi, aligning register allocation (eax/edx) across both virtual calls.
 * - The final ternary (StackPushInteger(nResult) ? 0 : -99) lowers to branchless neg/sbb/and 0x63/add -99.
 * 
 * Edge cases & return codes:
 * - Returns -100 (0xffffff9c) immediately if StackPopObject fails.
 * - If the object ID does not resolve to a valid BioGameObject or AsBioCreature() returns null, pushes the default sentinel -1.
 * - Returns 0 on successful StackPushInteger or -99 (0xffffff9d) if the VM stack push fails.
 */

#include "je_common.h"

struct BioCreature {
    int32_t GetCreatureStat();
};

struct BioGameObject {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual BioCreature* AsBioCreature();
};

struct BioObjectArray {
    BioGameObject* GetGameObject(const int32_t& nObjectId);
};

struct BioVirtualMachine {
    int32_t StackPopObject(uint32_t* pObjectId);
    int32_t StackPushInteger(int32_t nValue);
};

struct BioAppManager {
    uint8_t pad00[0x9c];
    BioVirtualMachine* m_pVirtualMachine;
    BioObjectArray* m_pObjectArray;

    BioObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern BioAppManager* g_pAppManager;

int32_t __stdcall sub_00484490(int32_t nCommandId, int32_t nParameters) {
    BioVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int32_t nResult = -1;
    uint32_t nObjectId;
    if (!pVM->StackPopObject(&nObjectId)) {
        return -100;
    }
    BioGameObject* pObject = g_pAppManager->GetObjectArray()->GetGameObject(nObjectId);
    if (pObject != 0 && pObject->AsBioCreature() != 0) {
        nResult = pObject->AsBioCreature()->GetCreatureStat();
    }
    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
