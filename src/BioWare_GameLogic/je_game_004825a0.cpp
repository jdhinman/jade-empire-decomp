// Function: je_game_004825a0
// Address:  0x004825a0 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:34:30.618Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004825a0
/*
 * Notes:
 * Purpose: sub_004825a0 (je_game_004825a0, BioWare_GameLogic.cpp) is a BioWare NWScript virtual machine command handler that queries a 16-bit unsigned integer attribute from a creature object and pushes it onto the VM integer stack.
 * 
 * Struct Layouts & Callees:
 * - Global singleton pointer g_pAppManager: offset +0x9c holds CVirtualMachine* (m_pVM), offset +0xa0 holds CGameObjectArray* (m_pObjectArray).
 * - CVirtualMachine::StackPopObject (je_crt_00694ca0, __thiscall, 1 arg): pops an object ID into uint32_t* outId and returns nonzero on success.
 * - CGameObjectArray::Lookup (je_game_00461950, __thiscall, 1 arg): resolves a uint32_t* object ID handle to a CGameObject* (or null).
 * - CGameObject vtable +0x18 (virtual slot 6): AsCreature(), returning CCreature* or null if the object is not a creature.
 * - CCreature offset +0x650: uint16_t field read via zero-extending movzx into the 32-bit result.
 * - CVirtualMachine::StackPushInteger (je_crt_00694940, __thiscall, 1 arg): pushes int32_t result onto the VM stack and returns nonzero on success.
 * 
 * ABI & Codegen Rationale:
 * - Uses __stdcall with two unused 32-bit stack parameters (commandId, numArgs), producing ret 0x8 and an 8-byte local frame (objectId at -0x8, lookupId at -0x4).
 * - Caching g_pAppManager->m_pVM in a local keeps it live in callee-saved ebx across all calls, whereas g_pAppManager is reloaded after StackPopObject to read m_pObjectArray.
 * - Assigning lookupId = objectId before loading objMgr = g_pAppManager->m_pObjectArray schedules the stack copy and +0xa0 dereference prior to MSVC 2003 shrink-wrapped push esi, matching both instruction order and the eax/edx register assignment on the repeated vtable +0x18 calls.
 * - Returning vm->StackPushInteger(result) ? 0 : -99 produces the branchless neg/sbb/and 0x63/add -99 sequence.
 * 
 * Edge Cases:
 * - Returns -100 (0xffffff9c) immediately if StackPopObject fails (VM stack underflow/type mismatch).
 * - Defaults the pushed integer to 0 if Lookup returns null or AsCreature() returns null; note AsCreature() is invoked twice (guard check then field access).
 * - Zero-extends the 16-bit creature field (range 0..65535) before pushing.
 * - Returns 0 on push success or -99 (0xffffff9d) if StackPushInteger fails.
 */

#include "je_common.h"

struct CCreature {
    uint8_t pad_000[0x650];
    uint16_t m_value;
};

struct CGameObject {
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual CCreature* AsCreature();
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* outId);
    int32_t StackPushInteger(int32_t value);
};

struct CGameObjectArray {
    CGameObject* Lookup(uint32_t* id);
};

struct CAppManager {
    uint8_t pad_00[0x9c];
    CVirtualMachine* m_pVM;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

int32_t __stdcall sub_004825a0(int32_t commandId, int32_t numArgs) {
    CVirtualMachine* vm = g_pAppManager->m_pVM;
    int32_t result = 0;
    uint32_t objectId;
    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }
    uint32_t lookupId = objectId;
    CGameObjectArray* objMgr = g_pAppManager->m_pObjectArray;
    CGameObject* obj = objMgr->Lookup(&lookupId);
    if (obj && obj->AsCreature()) {
        result = obj->AsCreature()->m_value;
    }
    return vm->StackPushInteger(result) ? 0 : -99;
}
