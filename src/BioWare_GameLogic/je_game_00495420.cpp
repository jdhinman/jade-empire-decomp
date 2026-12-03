// Function: je_game_00495420
// Address:  0x00495420 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:30:58.649Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00495420
/*
 * Notes:
 * Purpose: BioWare NWScript VM command handler (CNWVirtualMachineCommands::sub_00495420) in BioWare_GameLogic.cpp. Pops an object ID (je_crt_00694ca0) and a 32-bit integer value (je_crt_006948f0, default-initialized to 1) from the virtual machine stack, resolves the object handle via the global object array (je_game_00461950), verifies that the object dynamically casts to the target entity/creature subclass through vtable slot 6 (+0x18), and writes the popped integer into field +0x794 of that entity. Struct offsets: global app manager pointer holds CVirtualMachine* at +0x9c and CGameObjectArray* at +0xa0; CGameObject vtable slot 6 (+0x18) returns the target entity pointer, which stores a 32-bit integer property at +0x794. ABI and codegen rationale: __thiscall member function taking two unused 32-bit stack arguments (command ID and parameter count, ret 0x8) with a 12-byte local frame (nValue at -0xc, objectId at -0x8, lookupId at -0x4). Loading pVM before initializing nValue=1 schedules the store of 1 immediately before the first pop call; two separate early-return checks emit the shared VM error return (-100 / 0xffffff9c) inline before the lookup; copying objectId to lookupId and caching pObjArray matches the exact ecx/edx allocation and mov-before-push order; calling an inline setter on pObj->AsCreature() causes MSVC 2003 /O2 to spill nValue into edi across the second virtual call. Edge cases: returns -100 if either VM stack pop fails, and safely returns 0 with no write if the object ID is invalid or does not cast to the target subclass.
 */

#include "je_common.h"

struct CCreature {
    uint8_t pad0[0x794];
    int32_t m_field794;
    inline void SetField794(int32_t value) {
        m_field794 = value;
    }
};

struct CGameObject {
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual CCreature* AsCreature();
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pOutObjectId);
    int32_t StackPopInteger(int32_t* pOutValue);
};

struct CGameObjectArray {
    CGameObject* LookupObject(uint32_t* pObjectId);
};

struct CAppManager {
    uint8_t pad0[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t sub_00495420(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::sub_00495420(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t objectId;
    int32_t nValue = 1;
    if (!pVM->StackPopObject(&objectId)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    uint32_t lookupId = objectId;
    CGameObjectArray* pObjArray = g_pAppManager->m_pObjectArray;
    CGameObject* pObj = pObjArray->LookupObject(&lookupId);
    if (pObj != 0 && pObj->AsCreature() != 0) {
        pObj->AsCreature()->SetField794(nValue);
    }
    return 0;
}
