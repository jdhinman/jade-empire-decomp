// Function: je_crt_0049fc70
// Address:  0x0049fc70 (166 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:29:01.205Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049fc70
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetCreatureAnimMode (0x0049fc70, 166 bytes, __thiscall, 2 stack args, ret 0x8) implements a NWScript virtual machine command handler that pops a target object ID, queries the creature's animation state integer at offset +0x28, and pushes the result onto the script stack.
 * 
 * Parameters & object layout:
 * - nCommandId, nParameters: standard Aurora VM command handler signature (unused here).
 * - CGameApp: CVirtualMachine* m_pVirtualMachine at +0x9C (via inline GetVirtualMachine()), CGameServer* m_pServer at +0xA0 (via inline GetServer()).
 * - CGameObject: vtable slot 9 (+0x24) virtual CCreatureObject* AsCreature().
 * - CCreatureObject: CCreatureAnimData* m_pAnimData at +0x1B8.
 * - CCreatureAnimData: int m_nAnimMode at +0x28.
 * 
 * Algorithm & side effects:
 * 1. Initializes oidObject = 0xFFFFFFFF (OBJECT_INVALID), nError = 0, and nResult = 0.
 * 2. Pops oidObject via GetVirtualMachine()->StackPopObject(&oidObject). On failure, records VM stack underflow error -100 (0xFFFFFF9C).
 * 3. On success, looks up CGameObject* via GetServer()->GetGameObject(CObjectID(oidObject)). If non-NULL and both AsCreature() and AsCreature()->m_pAnimData are non-NULL, reads m_pAnimData->m_nAnimMode into nResult.
 * 4. Pushes nResult via StackPushInteger; returns -99 (0xFFFFFF9D, VM stack overflow) if the push fails, otherwise returns nError.
 * 
 * Compiler codegen:
 * - Inline GetVirtualMachine() and GetServer() getters on CGameApp reproduce MSVC 7.1's exact scratch-register phase (EAX/ECX/EDX) and cause `cmp [eax+0x1b8], edi` to reuse the zero-initialized result register EDI.
 * - Constructing CObjectID(oidObject) creates the second 4-byte stack slot in the 0x8-byte frame.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nID;
    CObjectID(uint32_t nID) : m_nID(nID) {}
};

struct CCreatureAnimData {
    uint8_t m_pad00[0x28];
    int m_nAnimMode; // +0x28
};

struct CCreatureObject {
    uint8_t m_pad00[0x1B8];
    CCreatureAnimData* m_pAnimData; // +0x1B8
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08();
    virtual CCreatureObject* AsCreature(); // +0x24 (slot 9)
};

struct CVirtualMachine {
    int StackPopObject(uint32_t* pOid);
    int StackPushInteger(int nValue);
};

struct CGameServer {
    CGameObject* GetGameObject(const CObjectID& oidObject);
};

struct CGameApp {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine; // +0x9C
    CGameServer* m_pServer;             // +0xA0

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameServer* GetServer() { return m_pServer; }
};

extern CGameApp* g_pGameApp;

struct CNWVirtualMachineCommands {
    int ExecuteCommandGetCreatureAnimMode(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetCreatureAnimMode(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;

    uint32_t oidObject = 0xFFFFFFFF;
    int nError = 0;
    int nResult = 0;

    if (g_pGameApp->GetVirtualMachine()->StackPopObject(&oidObject)) {
        CGameObject* pObj = g_pGameApp->GetServer()->GetGameObject(CObjectID(oidObject));
        if (pObj != 0 && pObj->AsCreature() != 0 && pObj->AsCreature()->m_pAnimData != 0) {
            nResult = pObj->AsCreature()->m_pAnimData->m_nAnimMode;
        }
    } else {
        nError = -100;
    }

    if (!g_pGameApp->GetVirtualMachine()->StackPushInteger(nResult)) {
        return -99;
    }
    return nError;
}
