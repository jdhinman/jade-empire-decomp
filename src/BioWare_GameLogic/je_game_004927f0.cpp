// Function: je_game_004927f0
// Address:  0x004927f0 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:21:57.578Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004927f0
/*
 * Notes:
 * BioWare_GameLogic.cpp script command handler (VA 0x004927F0, 131 bytes, __thiscall taking two unused 32-bit stack parameters commandId and numParams with callee cleanup ret 0x8 and a 12-byte local frame). Follows the standard BioWare Aurora/Odyssey virtual machine command pattern: it loads the global application singleton (g_pGameApp), retrieves the script virtual machine pointer at offset +0x9C, and pops two parameters from the VM stack via je_crt_00694ca0 (StackPopObject into local [esp+0x4]) and je_crt_006948f0 (StackPopInteger into local [esp+0xC]). If either stack pop fails (returns 0), the handler immediately aborts and returns -100 (0xFFFFFF9C, the standard BioWare VM stack-underflow/type-mismatch error code). On success, it copies the popped object ID into a temporary local slot ([esp+0x8]), fetches the object manager pointer from g_pGameApp at offset +0xA0, and invokes je_game_00461950 (ObjectManager::GetGameObject) passing the address of that copy. If the returned GameObject pointer is non-null, it invokes an inlined setter that queries vtable slot 31 (offset +0x7C) to obtain a typed component/sub-object interface; when non-null, it queries slot +0x7C again and writes the popped 32-bit integer into offset +0x04 of the returned component structure. Edge cases: failing either VM pop returns -100 without touching game state, whereas an invalid/missing object ID or an object whose vtable +0x7C query returns null is treated as a safe no-op returning 0 (VM command success). Codegen notes: splitting the two pop checks into separate early-return if statements produces the inline -100 epilogue at L17-L20; initializing idCopy before loading m_pObjectManager yields the exact L21-L26 instruction order and ecx/edx allocation; and inlining SetComponentValue(value) causes MSVC 2003 (/O2 /Ob2) to lazily push edi inside the non-null object branch and load the popped integer into edi prior to the first +0x7C virtual call.
 */

#include "je_common.h"

struct ComponentData {
    uint32_t m_nField00;
    int32_t m_nValue;
};

struct GameObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual ComponentData* GetComponent();

    void SetComponentValue(int32_t value) {
        if (GetComponent() != 0) {
            GetComponent()->m_nValue = value;
        }
    }
};

struct VirtualMachine {
    int32_t StackPopObject(uint32_t* outObjectId);
    int32_t StackPopInteger(int32_t* outValue);
};

struct ObjectManager {
    GameObject* GetGameObject(const uint32_t* objectId);
};

struct GameApp {
    uint8_t m_pad00[0x9c];
    VirtualMachine* m_pVirtualMachine;
    ObjectManager* m_pObjectManager;
};

extern GameApp* g_pGameApp;

struct ScriptCommands {
    int32_t sub_004927f0(int32_t commandId, int32_t numParams);
};

int32_t ScriptCommands::sub_004927f0(int32_t commandId, int32_t numParams) {
    int32_t value;
    uint32_t objectId;
    VirtualMachine* vm = g_pGameApp->m_pVirtualMachine;
    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }
    if (!vm->StackPopInteger(&value)) {
        return -100;
    }
    uint32_t idCopy = objectId;
    ObjectManager* mgr = g_pGameApp->m_pObjectManager;
    GameObject* obj = mgr->GetGameObject(&idCopy);
    if (obj != 0) {
        obj->SetComponentValue(value);
    }
    return 0;
}
