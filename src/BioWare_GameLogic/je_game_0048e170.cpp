// Function: je_game_0048e170
// Address:  0x0048e170 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:43:54.610Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e170
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler (BioWare_GameLogic.cpp, 136 bytes) that pops a target object ID and a signed 32-bit integer parameter from the scripting VM stack and updates both an integer virtual property and a synchronized float property on the resolved game object.
 * 
 * Struct & Vtable Offsets:
 * - Global GameEngine* (g_gameEngine): +0x9c holds ScriptVM* (vm), +0xa0 holds ObjectManager* (objectManager).
 * - ScriptVM: je_crt_00694ca0 pops a 32-bit object ID into outObjectId (returns non-zero on success); je_crt_006948f0 pops a signed 32-bit integer into outValue (returns non-zero on success).
 * - ObjectManager: je_game_004611b0 resolves a GameObject* from a pointer to a 32-bit ObjectId handle.
 * - GameObject: vtable slot 60 (offset +0xf0) takes the signed int32_t value via __thiscall; non-virtual method je_crt_004c8da0 takes (float value, int32_t flag) via __thiscall and is called with (float)value and flag = 1.
 * 
 * ABI & Codegen Rationale:
 * - Non-static member function using implicit __thiscall (2 unused 4-byte stack parameters, callee-cleanup ret 0x8) with a 12-byte local frame (value at [esp+0x4], objectId at [esp+0x8], temporary ObjectId at [esp+0xc] after push esi).
 * - Using two separate early-return if checks causes MSVC .NET 2003 (/O2 /Oy) to merge both error exits into a single inline return -100 (0xffffff9c) block right after the second pop instead of sinking it to the function tail.
 * - Passing uint32_t objectId into an inlined ObjectManager::GetGameObject(const ObjectId&) with a converting constructor ObjectId(uint32_t) constructs the temporary at [esp+0xc] prior to pushing its address while allocating ecx to g_gameEngine/objectManager and edx to lea edx,[esp+0xc], matching all 45 instructions verbatim.
 * - Signed int32_t for value generates the exact x87 fild DWORD PTR [esp+0x4] / push 1 / push ecx / fstp DWORD PTR [esp] float-passing sequence.
 * 
 * Edge Cases:
 * - If either StackPopObject or StackPopInteger returns 0 (VM stack underflow/type mismatch), the handler aborts immediately and returns -100 (0xffffff9c) without touching the object manager.
 * - If LookupObject returns NULL (invalid or destroyed object ID), both mutator calls on GameObject are skipped and the handler still returns 0 (success).
 */

#include "je_common.h"

struct ObjectId {
    uint32_t id;
    ObjectId(uint32_t v) : id(v) {}
};

class GameObject {
public:
    virtual void vfn_00();
    virtual void vfn_01();
    virtual void vfn_02();
    virtual void vfn_03();
    virtual void vfn_04();
    virtual void vfn_05();
    virtual void vfn_06();
    virtual void vfn_07();
    virtual void vfn_08();
    virtual void vfn_09();
    virtual void vfn_10();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void vfn_16();
    virtual void vfn_17();
    virtual void vfn_18();
    virtual void vfn_19();
    virtual void vfn_20();
    virtual void vfn_21();
    virtual void vfn_22();
    virtual void vfn_23();
    virtual void vfn_24();
    virtual void vfn_25();
    virtual void vfn_26();
    virtual void vfn_27();
    virtual void vfn_28();
    virtual void vfn_29();
    virtual void vfn_30();
    virtual void vfn_31();
    virtual void vfn_32();
    virtual void vfn_33();
    virtual void vfn_34();
    virtual void vfn_35();
    virtual void vfn_36();
    virtual void vfn_37();
    virtual void vfn_38();
    virtual void vfn_39();
    virtual void vfn_40();
    virtual void vfn_41();
    virtual void vfn_42();
    virtual void vfn_43();
    virtual void vfn_44();
    virtual void vfn_45();
    virtual void vfn_46();
    virtual void vfn_47();
    virtual void vfn_48();
    virtual void vfn_49();
    virtual void vfn_50();
    virtual void vfn_51();
    virtual void vfn_52();
    virtual void vfn_53();
    virtual void vfn_54();
    virtual void vfn_55();
    virtual void vfn_56();
    virtual void vfn_57();
    virtual void vfn_58();
    virtual void vfn_59();
    virtual void SetStatInt(int32_t value);

    void SetStatFloat(float value, int32_t flag);
};

class ScriptVM {
public:
    int32_t StackPopObject(uint32_t* outObjectId);
    int32_t StackPopInteger(int32_t* outValue);
};

class ObjectManager {
public:
    GameObject* LookupObject(const ObjectId* objectId);
    GameObject* GetGameObject(const ObjectId& objectId) {
        return LookupObject(&objectId);
    }
};

struct GameEngine {
    uint8_t pad_00[0x9c];
    ScriptVM* vm;
    ObjectManager* objectManager;
};

extern GameEngine* g_gameEngine;

class ScriptCommandHandler {
public:
    int32_t sub_0048e170(int32_t commandId, int32_t numParameters);
};

int32_t ScriptCommandHandler::sub_0048e170(int32_t commandId, int32_t numParameters) {
    uint32_t objectId;
    int32_t value;
    ScriptVM* vm = g_gameEngine->vm;
    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }
    if (!vm->StackPopInteger(&value)) {
        return -100;
    }
    GameObject* obj = g_gameEngine->objectManager->GetGameObject(objectId);
    if (obj) {
        obj->SetStatInt(value);
        obj->SetStatFloat((float)value, 1);
    }
    return 0;
}
