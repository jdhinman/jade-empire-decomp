// Function: je_game_00484290
// Address:  0x00484290 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:32:44.608Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484290
/*
 * Notes:
 * NWScript virtual machine command handler in BioWare_GameLogic.cpp (sub_00484290, __thiscall member of CVirtualMachineCommands taking two stack arguments commandId and numParams, ret 0x8). Reads the global application pointer g_pGameApp and accesses CVirtualMachine* at offset 0x9c and CGameObjectArray* at offset 0xa0. Pops an object ID (je_crt_00694ca0) and an integer parameter (je_crt_006948f0) from the VM stack; if either pop fails, returns VM error code -100 (0xffffff9c) without modifying game state. Otherwise looks up the CGameObject* through CGameObjectArray::GetGameObject (je_game_00461950) using a const uint32_t& temporary initialized from the popped int32_t ID. If the object exists and its virtual downcast at vtable offset +0x28 (slot 10, AsSubObject) returns non-null, calls the virtual downcast a second time and passes the popped integer to the subtype's __thiscall mutator method. Null objects or objects of the wrong subtype are silently ignored and return 0 (success). ABI/codegen notes: using the inline GetObjectArray() accessor and short-circuit && matches MSVC .NET 2003 /O2 register selection (ecx for g_pGameApp/m_pObjectArray, edx for &temp) and the exact pre-call argument push before the second virtual downcast.
 */

#include "je_common.h"

struct CSubObject {
    void ApplyValue(int32_t value);
};

struct CGameObject {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual CSubObject* AsSubObject();
};

struct CVirtualMachine {
    int32_t StackPopObject(int32_t* outObjectId);
    int32_t StackPopInt(int32_t* outValue);
};

struct CGameObjectArray {
    CGameObject* GetGameObject(const uint32_t& objectId);
};

struct CGameApp {
    uint8_t m_pad0[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CGameApp* g_pGameApp;

class CVirtualMachineCommands {
public:
    int32_t sub_00484290(int32_t commandId, int32_t numParams);
};

int32_t CVirtualMachineCommands::sub_00484290(int32_t commandId, int32_t numParams) {
    int32_t objectId;
    int32_t paramValue;
    CVirtualMachine* vm = g_pGameApp->m_pVirtualMachine;
    if (vm->StackPopObject(&objectId) && vm->StackPopInt(&paramValue)) {
        CGameObject* obj = g_pGameApp->GetObjectArray()->GetGameObject(objectId);
        if (obj != 0 && obj->AsSubObject() != 0) {
            obj->AsSubObject()->ApplyValue(paramValue);
        }
        return 0;
    }
    return -100;
}
