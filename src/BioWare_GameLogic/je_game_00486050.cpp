// Function: je_game_00486050
// Address:  0x00486050 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:58:17.032Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00486050
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler in BioWare_GameLogic.cpp (Jade Empire: Special Edition). It pops a 32-bit object identifier from the script VM stack, resolves the corresponding GameObject through the object manager, checks whether the object implements the subtype interface at vtable slot 6 (+0x18), reads an integer property from that subtype object (defaulting to 0 if the object or subtype cast is null), and pushes the resulting integer back onto the VM stack.
 * 
 * Struct Offsets & Callees:
 * - Global context pointer g_pApp (ds:<addr>): +0x9c holds VirtualMachine*, +0xa0 holds GameObjectManager*.
 * - VirtualMachine::StackPopObject (je_crt_00694ca0): __thiscall taking uint32_t* outObjId, returns non-zero int32_t on success.
 * - GameObjectManager::GetObjectById (je_game_00461950): __thiscall taking const ObjectId&, returns GameObject* or null.
 * - GameObject vtable +0x18 (slot 6, AsSubObject): virtual __thiscall returning GameSubObject* or null.
 * - GameSubObject::GetValue (je_crt_004bdbe0): __thiscall returning int32_t.
 * - VirtualMachine::StackPushInt (je_crt_00694940): __thiscall taking int32_t value, returns non-zero int32_t on success.
 * 
 * ABI & MSVC 2003 Codegen Rationale:
 * - Uses __stdcall with two unused 4-byte stack parameters (commandId, numParams; ret 0x8) matching BioWare's NWScript command dispatch convention.
 * - Local frame is 8 bytes: objId at [esp+0x8] and the temporary ObjectId at [esp+0xc]. Caching g_pApp->vm in a local pointer keeps it in ebx across calls, whereas g_pApp is reloaded after StackPopObject to read +0xa0.
 * - Initializing int32_t result = 0 before StackPopObject causes MSVC 2003 to save edi and emit xor edi, edi in the prologue while shrink-wrapping push esi after the early return.
 * - Passing objId through an implicit ObjectId(uint32_t) constructor into an inlined GameObjectManager::GetGameObject(ObjectId) schedules the stack copy mov [esp+0xc], edx immediately before loading objMgr into ecx.
 * - Calling obj->AsSubObject() in both the null guard and the call expression reproduces the repeated virtual dispatch at [esi]+0x18.
 * - Returning -99 on StackPushInt failure and 0 on success compiles to the branchless neg/sbb/and 0x63/add -99 epilogue.
 * 
 * Edge Cases:
 * - Stack pop failure returns -100 (0xFFFFFF9C, VM stack underflow) immediately without querying the object manager.
 * - Null GameObject or null subtype pointer safely falls through and pushes default value 0.
 * - Stack push failure returns -99 (0xFFFFFF9D, VM stack overflow); success returns 0.
 */

#include "je_common.h"

struct ObjectId {
    uint32_t value;
    ObjectId(uint32_t v) : value(v) {}
};

struct GameSubObject {
    int32_t GetValue();
};

struct GameObject {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual GameSubObject* AsSubObject();
};

struct VirtualMachine {
    int32_t StackPopObject(uint32_t* outObjId);
    int32_t StackPushInt(int32_t value);
};

struct GameObjectManager {
    GameObject* GetObjectById(const ObjectId& objId);
    GameObject* GetGameObject(ObjectId id) {
        return GetObjectById(id);
    }
};

struct GameApp {
    uint8_t pad_00[0x9c];
    VirtualMachine* vm;
    GameObjectManager* objMgr;
};

extern GameApp* g_pApp;

int32_t __stdcall sub_00486050(int32_t commandId, int32_t numParams) {
    VirtualMachine* vm = g_pApp->vm;
    uint32_t objId;
    int32_t result = 0;
    if (!vm->StackPopObject(&objId)) {
        return -100;
    }
    GameObject* obj = g_pApp->objMgr->GetGameObject(objId);
    if (obj && obj->AsSubObject()) {
        result = obj->AsSubObject()->GetValue();
    }
    if (!vm->StackPushInt(result)) {
        return -99;
    }
    return 0;
}
