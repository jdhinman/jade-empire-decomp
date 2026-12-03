// Function: je_game_004856f0
// Address:  0x004856f0 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:32:49.911Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004856f0
/*
 * Notes:
 * NWScript VM command handler in BioWare_GameLogic.cpp (sub_004856f0, 134 bytes) that retrieves an integer property from a creature object and pushes it onto the script VM stack.
 * 
 * Behavior & Control Flow:
 * 1. Loads the ScriptVM pointer from g_pAppContext+0x9c (cached in ebx) and initializes result to 0 (edi) before calling ScriptVM::StackPopObject(&objectId) (je_crt_00694ca0). If popping fails (returns 0), returns -100 (0xffffff9c, script stack underflow error) immediately without performing an object lookup.
 * 2. Copies the popped objectId into a second 4-byte stack slot (lookupId) and loads ObjectManager* from g_pAppContext+0xa0, calling ObjectManager::LookupObject(&lookupId) (je_game_00461950) to resolve a GameObject*.
 * 3. If the returned GameObject* is non-null, calls virtual slot 15 (vtable offset +0x3c, AsCreature()). If non-null, invokes vtable offset +0x3c a second time and reads the 32-bit integer at CreatureObject offset +0x46c into result.
 * 4. Calls ScriptVM::StackPushInteger(result) (je_crt_00694940). Returns 0 on success or -99 (0xffffff9d, script stack overflow error) on failure, which MSVC 2003 lowers to branchless neg/sbb/and 0x63/add -99.
 * 
 * Struct Offsets:
 * - AppContext (via global pointer g_pAppContext): +0x9c ScriptVM*, +0xa0 ObjectManager*.
 * - GameObject vtable: +0x3c (index 15) virtual CreatureObject* AsCreature().
 * - CreatureObject: +0x46c int32_t creature property value.
 * 
 * ABI & Codegen Rationale:
 * - Uses __stdcall with two unused 4-byte stack parameters (commandId, argCount) matching ret 0x8.
 * - Initializing result = 0 before StackPopObject causes MSVC 2003 to push edi in the prologue and zero it before the early -100 exit, while deferring push esi until right before LookupObject.
 * - Storing g_pAppContext->objectManager in a local ObjectManager* variable before calling LookupObject(&lookupId) causes MSVC to load g_pAppContext into eax rather than directly targeting ecx, interleaving the local copy store [esp+0xc] and objectManager load before push esi, selecting edx for lea edx, [esp+0x10], and consequently matching the exact eax/edx register assignment for the two consecutive vtable +0x3c calls.
 * 
 * Edge Cases:
 * - Invalid or unknown object IDs (LookupObject returns null) and non-creature GameObjects (AsCreature() returns null) safely push 0 onto the VM stack and return 0.
 * - StackPopObject failure returns -100 without touching the object manager; StackPushInteger failure returns -99.
 */

#include "je_common.h"

struct CreatureObject {
    uint8_t pad_000[0x46c];
    int32_t field_46c;
};

struct GameObject {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual CreatureObject* AsCreature();
};

struct ScriptVM {
    int32_t StackPopObject(uint32_t* outObjectId);
    int32_t StackPushInteger(int32_t value);
};

struct ObjectManager {
    GameObject* LookupObject(uint32_t* objectId);
};

struct AppContext {
    uint8_t pad_000[0x9c];
    ScriptVM* scriptVm;
    ObjectManager* objectManager;
};

extern AppContext* g_pAppContext;

int32_t __stdcall sub_004856f0(int32_t commandId, int32_t argCount) {
    ScriptVM* vm = g_pAppContext->scriptVm;
    uint32_t objectId;
    int32_t result = 0;
    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }
    uint32_t lookupId = objectId;
    ObjectManager* mgr = g_pAppContext->objectManager;
    GameObject* obj = mgr->LookupObject(&lookupId);
    if (obj != 0) {
        if (obj->AsCreature() != 0) {
            result = obj->AsCreature()->field_46c;
        }
    }
    if (!vm->StackPushInteger(result)) {
        return -99;
    }
    return 0;
}
