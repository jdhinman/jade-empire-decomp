// Function: je_game_00489280
// Address:  0x00489280 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:33:18.388Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00489280
/*
 * Notes:
 * Purpose: BioWare NWScript virtual machine command handler in BioWare_GameLogic.cpp (134 bytes, 49 instructions). It pops an object ID from the VM stack via je_crt_00694ca0 (StackPopObject), resolves the object pointer via je_game_00461950 (ObjectArray::GetGameObject), verifies it is a creature, reads a 32-bit integer property from the creature object, and pushes that integer onto the VM stack via je_crt_00694940 (StackPushInteger).
 * 
 * Struct & Vtable Offsets:
 * - Global GameApp* g_pGameApp:
 *   - +0x9c: VirtualMachine* m_pVM (cached in ebx across both VM calls)
 *   - +0xa0: ObjectArray* m_pObjectArray
 * - GameObject vtable:
 *   - +0x18 (slot 6): CreatureObject* AsCreature(), invoked twice (once for the null check and once to fetch the creature pointer)
 * - CreatureObject:
 *   - +0x794: int32_t field returned to the script VM
 * 
 * ABI & Codegen Rationale:
 * - Callee-cleanup 2-stack-arg ABI (ret 0x8) with unused commandId and numParams parameters (standard NWScript command handler signature; ecx is unused on entry, so __stdcall emits identical x86 to a __thiscall method with unused this).
 * - Local frame is 8 bytes: objectId at [esp+0x8] (before push esi) and copyId at [esp+0xc] (shifting to [esp+0x10] after push esi). Loading g_pGameApp->m_pObjectArray into a local pointer before calling GetGameObject(const uint32_t&) preserves mov eax, ds:<addr> and schedules mov [esp+0xc], edx before push esi, which also aligns the free-register order so the two virtual calls use eax then edx.
 * - The ternary return vm->StackPushInteger(result) ? 0 : -99 compiles to the branchless neg/sbb/and 0x63/add -99 epilogue.
 * 
 * Edge Cases & Return Codes:
 * - Returns -100 (0xFFFFFF9C, VM stack underflow) immediately if StackPopObject fails.
 * - If the object ID does not resolve (GetGameObject returns null) or the resolved object is not a creature (AsCreature() returns null), pushes default value 0.
 * - Returns 0 on success or -99 (0xFFFFFF9D, VM stack overflow/push failure) if StackPushInteger returns 0.
 */

#include "je_common.h"

struct CreatureObject {
    uint8_t pad000[0x794];
    int32_t m_value794;
};

struct GameObject {
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual CreatureObject* AsCreature();
};

struct ObjectArray {
    GameObject* GetGameObject(const uint32_t& objectId);
};

struct VirtualMachine {
    int32_t StackPopObject(uint32_t* outObjectId);
    int32_t StackPushInteger(int32_t value);
};

struct GameApp {
    uint8_t pad00[0x9c];
    VirtualMachine* m_pVM;
    ObjectArray* m_pObjectArray;
};

extern GameApp* g_pGameApp;

int32_t __stdcall sub_00489280(int32_t commandId, int32_t numParams) {
    VirtualMachine* vm = g_pGameApp->m_pVM;
    uint32_t objectId;
    int32_t result = 0;
    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }
    uint32_t copyId = objectId;
    ObjectArray* objectArray = g_pGameApp->m_pObjectArray;
    GameObject* obj = objectArray->GetGameObject(copyId);
    if (obj) {
        if (obj->AsCreature()) {
            result = obj->AsCreature()->m_value794;
        }
    }
    return vm->StackPushInteger(result) ? 0 : -99;
}
