// Function: je_game_00482020
// Address:  0x00482020 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:31:56.601Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482020
/*
 * Notes:
 * NWScript virtual machine command handler in BioWare_GameLogic.cpp (CNWVirtualMachineCommands::sub_00482020). Pops a target object ID via CVirtualMachine::StackPopObject (je_crt_00694ca0) and a 32-bit value via CVirtualMachine::StackPopInteger (je_crt_006948f0) from the VM pointer at g_pGameApp+0x9c. On either stack pop failure, returns VM error code -100 (0xffffff9c). On success, retrieves the object array at g_pGameApp+0xa0, looks up the CGameObject via CGameObjectArray::GetGameObject (je_game_00461950) using a stack-materialized CObjectId reference, verifies the object is non-null and casts it to CGameCreature via virtual slot 6 (vtable offset +0x18, AsCreature), and writes the popped 32-bit value into CGameCreature+0x70c before returning 0. Edge cases: invalid object IDs or non-creature objects silently no-op and return 0. ABI/codegen notes: __thiscall member function with two standard unused command-handler parameters (nCommandId, nParameters -> ret 0x8); short-circuit AND places the -100 error epilogue at the tail; inline GetObjectArray() + const CObjectId& reproduces the exact ecx/edx load/push schedule at L17-L22; inline CGameCreature::SetField70c reproduces the shrink-wrapped push edi / mov edi,[esp+0x10] / pop edi around the second AsCreature() virtual call.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pObjectId);
    int32_t StackPopInteger(int32_t* pValue);
};

class CGameCreature {
public:
    uint8_t m_pad0[0x70c];
    int32_t m_nField70c;

    void SetField70c(int32_t nValue) {
        m_nField70c = nValue;
    }
};

class CGameObject {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual CGameCreature* AsCreature();
};

struct CObjectId {
    uint32_t id;
    CObjectId(uint32_t v) : id(v) {}
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(const CObjectId& rObjectId);
};

class CGameApp {
public:
    uint8_t m_pad0[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;

    CGameObjectArray* GetObjectArray() {
        return m_pObjectArray;
    }
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int32_t sub_00482020(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::sub_00482020(int32_t nCommandId, int32_t nParameters) {
    int32_t nValue;
    uint32_t nObjectId;
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    if (pVM->StackPopObject(&nObjectId) && pVM->StackPopInteger(&nValue)) {
        CGameObject* pObject = g_pGameApp->GetObjectArray()->GetGameObject(nObjectId);
        if (pObject != 0 && pObject->AsCreature() != 0) {
            pObject->AsCreature()->SetField70c(nValue);
        }
        return 0;
    }
    return -100;
}
