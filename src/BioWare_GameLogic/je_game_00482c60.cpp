// Function: je_game_00482c60
// Address:  0x00482c60 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:21:39.142Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482c60
/*
 * Notes:
 * Function sub_00482c60 (BioWare_GameLogic.cpp, 140 bytes) is an NWScript virtual machine command handler following BioWare's Aurora/Odyssey/Jade Empire command signature (two unused 32-bit stack arguments with callee cleanup ret 0x8). It fetches the global application/engine manager pointer g_pAppManager and reads the CVirtualMachine pointer at offset +0x9c. It initializes the integer return value to 0 and pops a 32-bit object ID from the VM stack via CVirtualMachine::StackPopObject (je_crt_00694ca0); if popping fails, it returns VM error code -100 (0xFFFFFF9C). On success, it copies the popped object ID into a second 4-byte stack slot and retrieves the CGameObject pointer from the object array at g_pAppManager+0xa0 (accessed via an inline GetObjectArray() getter) by calling CGameObjectArray::GetGameObject (je_game_00461950). If the returned object pointer is non-null, it invokes virtual method +0x18 (vtable slot 6, AsCreature()) to check whether the object is a creature. Because the original source evaluates object->AsCreature() both in the guard condition and in the body without caching the result, vtable slot +0x18 is called a second time when non-null, followed by creature vtable slot +0x11c (slot 71) to fetch the integer state value. For null objects or non-creature objects, the default value 0 is preserved. Finally, it pushes the integer result onto the VM stack via CVirtualMachine::StackPushInteger (je_crt_00694940), returning 0 on success or -99 (0xFFFFFF9D) on stack push failure (compiled branchlessly by MSVC 2003 via neg/sbb/and 0x63/add -99). Modders hooking this command should keep the -100/-99 VM error contract intact and note that non-creature object IDs safely yield 0 rather than an error.
 */

#include "je_common.h"

struct CCreature {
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
    virtual void vfn_60();
    virtual void vfn_61();
    virtual void vfn_62();
    virtual void vfn_63();
    virtual void vfn_64();
    virtual void vfn_65();
    virtual void vfn_66();
    virtual void vfn_67();
    virtual void vfn_68();
    virtual void vfn_69();
    virtual void vfn_70();
    virtual int32_t GetCreatureState();
};

struct CGameObject {
    virtual void vfn_00();
    virtual void vfn_01();
    virtual void vfn_02();
    virtual void vfn_03();
    virtual void vfn_04();
    virtual void vfn_05();
    virtual CCreature* AsCreature();
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* outObjectId);
    int32_t StackPushInteger(int32_t value);
};

struct CGameObjectArray {
    CGameObject* GetGameObject(const uint32_t* objectId);
};

struct CAppManager {
    uint8_t pad_00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pAppManager;

int32_t __stdcall sub_00482c60(int32_t commandId, int32_t paramCount) {
    uint32_t objectId;
    CGameObject* object;
    int32_t result = 0;
    CVirtualMachine* vm = g_pAppManager->m_pVirtualMachine;
    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }
    uint32_t tempId = objectId;
    object = g_pAppManager->GetObjectArray()->GetGameObject(&tempId);
    if (object != 0 && object->AsCreature() != 0) {
        result = object->AsCreature()->GetCreatureState();
    }
    return vm->StackPushInteger(result) ? 0 : -99;
}
