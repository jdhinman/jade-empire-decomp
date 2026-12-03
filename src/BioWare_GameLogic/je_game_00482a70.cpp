// Function: je_game_00482a70
// Address:  0x00482a70 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:43:08.988Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482a70
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler (BioWare_GameLogic.cpp, 137 bytes) that pops a target object ID from the script VM stack, resolves the CGameObject instance, downcasts it via vtable slot 6 (offset 0x18), reads an integer state value via je_game_004369d0, and pushes the resulting integer (defaulting to 0 if the object is missing or fails the downcast) back onto the VM stack.
 * 
 * Struct offsets & callees:
 * - Global application/manager singleton pointer (g_pGameApp): offset +0x9c holds CVirtualMachine* (used for StackPopObject je_crt_00694ca0 and StackPushInteger je_crt_00694940), and offset +0xa0 holds CObjectManager* (used for GetGameObject lookup je_game_00461950).
 * - CGameObject vtable +0x18 (7th virtual slot, index 6): virtual downcast accessor (AsSubObject) returning CSubObject* or NULL.
 * - CSubObject::GetValue (je_game_004369d0): __thiscall getter returning an int32_t.
 * 
 * ABI & codegen rationale:
 * - Uses __stdcall with two unused 32-bit stack parameters (commandId, numParams) matching ret 0x8 and 8-byte local stack frame (objId + temporary ObjectId).
 * - Initializing result = 0 before StackPopObject keeps edi live in the prologue (xor edi, edi scheduled before je_crt_00694ca0), while esi is shrink-wrapped inside the post-pop path.
 * - Passing objId through ObjectId(uint32_t) into inline CObjectManager::GetGameObject(ObjectId) calling GetGameObjectInternal(const ObjectId&) generates the copy to [esp+0xc] prior to loading [eax+0xa0] and passes its stack address via lea edx,[esp+0x10].
 * - Calling obj->AsSubObject() in both the null check and method invocation forces two virtual calls through vtable+0x18 because MSVC 2003 cannot CSE virtual calls.
 * - Returning -99 on push failure and 0 on success compiles branchlessly to neg/sbb/and 0x63/add -99.
 * 
 * Edge cases:
 * - Stack underflow on pop immediately returns VM error -100 (0xffffff9c) without touching the object manager.
 * - Invalid object ID (NULL CGameObject*) or mismatched object type (vtable+0x18 returns NULL) safely skips je_game_004369d0 and pushes default value 0.
 * - Stack overflow on push returns VM error -99 (0xffffff9d).
 */

#include "je_common.h"

struct ObjectId {
    uint32_t value;
    ObjectId(uint32_t v) : value(v) {}
};

struct CSubObject {
    int32_t GetValue();
};

struct CGameObject {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual CSubObject* AsSubObject();
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* outObjId);
    int32_t StackPushInteger(int32_t value);
};

struct CObjectManager {
    CGameObject* GetGameObjectInternal(const ObjectId& objId);
    inline CGameObject* GetGameObject(ObjectId objId) {
        return GetGameObjectInternal(objId);
    }
};

struct CGameApp {
    uint8_t pad_00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CObjectManager* m_pObjectManager;
};

extern CGameApp* g_pGameApp;

int32_t __stdcall sub_00482a70(int32_t commandId, int32_t numParams) {
    uint32_t objId;
    int32_t result = 0;
    CVirtualMachine* vm = g_pGameApp->m_pVirtualMachine;
    if (!vm->StackPopObject(&objId)) {
        return -100;
    }
    CGameObject* obj = g_pGameApp->m_pObjectManager->GetGameObject(objId);
    if (obj && obj->AsSubObject()) {
        result = obj->AsSubObject()->GetValue();
    }
    if (!vm->StackPushInteger(result)) {
        return -99;
    }
    return 0;
}
