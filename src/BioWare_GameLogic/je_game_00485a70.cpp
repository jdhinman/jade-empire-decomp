// Function: je_game_00485a70
// Address:  0x00485a70 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:27:51.536Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485a70
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler (sub_00485a70, 141 bytes, BioWare_GameLogic.cpp). It pops an object ID from the scripting VM stack via je_crt_00694ca0 (CVirtualMachine::StackPopObject), looks up the corresponding CGameObject* through the object array via je_game_00461950 (CGameObjectArray::GetGameObject), queries the object's vtable slot 6 (+0x18) to obtain a sub-object/component pointer, invokes je_game_004b8340 on that component to read an integer value, and pushes that integer onto the VM stack via je_crt_00694940 (CVirtualMachine::StackPushInt).
 * 
 * Struct Offsets & Globals:
 * - Global CAppManager* pointer (ds:<addr>):
 *   - +0x9c: CVirtualMachine* (cached in ebx across the function)
 *   - +0xa0: CGameObjectArray* (reloaded from the global after StackPopObject)
 * - CGameObject vtable:
 *   - +0x18 (slot 6): virtual component/type accessor returning a pointer (called twice when non-null because virtual calls cannot be CSE'd across dispatch).
 * 
 * ABI & Codegen Rationale:
 * - Uses __stdcall callee-cleanup with 2 unused 4-byte stack arguments (ret 0x8, standard NWScript command signature taking commandId and paramCount) and an 8-byte local frame for objectId (-0x8) and lookupId (-0x4).
 * - Initializing result = 0 before StackPopObject emits xor edi, edi before the first call and defers push esi until object lookup.
 * - Accessing m_pObjectArray via inline GetAppManager()->GetObjectArray() keeps the global reload in eax (mov eax, ds:<addr>; mov [esp+0xc], edx; mov ecx, [eax+0xa0]) before push esi, preserving the exact instruction order and the edx/eax/edx round-robin register allocation across the two vtable calls.
 * - Returning vm->StackPushInt(result) ? 0 : -99 produces MSVC 2003's branchless neg/sbb/and 0x63/add -99 sequence.
 * 
 * Edge Cases:
 * - Returns -100 (0xffffff9c, stack pop error) immediately if StackPopObject fails.
 * - If GetGameObject returns null or vtable+0x18 returns null, result evaluates to 0 and is still pushed onto the VM stack.
 * - Returns -99 (0xffffff9d, stack push error) if StackPushInt fails, or 0 on success.
 */

#include "je_common.h"

struct CTargetComponent {
    int32_t GetStatus();
};

struct CGameObject {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CTargetComponent* AsTarget();
};

struct CGameObjectArray {
    CGameObject* GetGameObject(const uint32_t* pObjectId);
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pObjectId);
    int32_t StackPushInt(int32_t value);
};

struct CAppManager {
    uint8_t pad_00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
    inline CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pAppManager;

static inline CAppManager* GetAppManager() {
    return g_pAppManager;
}

int32_t __stdcall sub_00485a70(int32_t commandId, int32_t paramCount) {
    (void)commandId;
    (void)paramCount;
    CVirtualMachine* vm = GetAppManager()->m_pVirtualMachine;
    uint32_t objectId;
    int32_t result = 0;

    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }

    uint32_t lookupId = objectId;
    CGameObject* object = GetAppManager()->GetObjectArray()->GetGameObject(&lookupId);
    if (object != 0) {
        result = object->AsTarget() ? object->AsTarget()->GetStatus() : 0;
    }

    return vm->StackPushInt(result) ? 0 : -99;
}
