// Function: je_game_00482140
// Address:  0x00482140 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:30:08.087Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482140
/*
 * Notes:
 * NWScript VM command handler (CNWVirtualMachineCommands::sub_00482140, __thiscall taking two unused 32-bit command-dispatch arguments nCommandId and nParameters, ret 0x8). Reads the global game engine singleton (g_pGameEngine) to obtain the script virtual machine at offset +0x9c (CVirtualMachine*) and pops two arguments from the VM stack: an object ID via je_crt_00694ca0 (StackPopObject) and a 32-bit integer (or 32-bit scalar) via je_crt_006948f0 (StackPopInteger). If either stack pop fails (returns 0), the handler immediately returns -100 (0xffffff9c, standard NWScript VM stack underflow/type error code). Otherwise, it reloads g_pGameEngine, fetches the object table at offset +0xa0 (CGameObjectArray*), and resolves the object pointer via je_game_00461950 (GetObjectById taking a pointer/const-ref to a stack copy of the object ID). If the returned CGameObject* is non-null, it invokes vtable slot 6 (offset +0x18, AsCreature) to check that the object is a creature; if non-null, it calls AsCreature() again and writes the popped 32-bit value to CCreature offset +0x710 via an inline setter (triggering shrink-wrapped push/pop edi around the write). Returns 0 on success even when the target object ID does not resolve or is not a creature (silent no-op on invalid/non-creature targets).
 */

#include "je_common.h"

struct CCreature {
    uint8_t pad_00[0x710];
    int32_t m_nField710;
    void SetField710(int32_t nVal) {
        m_nField710 = nVal;
    }
};

struct CGameObject {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual CCreature* AsCreature();
};

struct CGameObjectArray {
    CGameObject* GetObjectById(const uint32_t* pId);
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pObjectId);
    int32_t StackPopInteger(int32_t* pValue);
};

struct CGameEngine {
    uint8_t pad_00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CGameEngine* g_pGameEngine;

struct CNWVirtualMachineCommands {
    int32_t sub_00482140(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::sub_00482140(int32_t nCommandId, int32_t nParameters) {
    uint32_t nObjectId;
    int32_t nValue;
    CVirtualMachine* pVM = g_pGameEngine->m_pVirtualMachine;
    if (pVM->StackPopObject(&nObjectId) && pVM->StackPopInteger(&nValue)) {
        uint32_t nKey = nObjectId;
        CGameObjectArray* pArray = g_pGameEngine->m_pObjectArray;
        CGameObject* pObj = pArray->GetObjectById(&nKey);
        if (pObj != 0 && pObj->AsCreature() != 0) {
            pObj->AsCreature()->SetField710(nValue);
        }
        return 0;
    }
    return -100;
}
