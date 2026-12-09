// Function: je_game_00484a40
// Address:  0x00484a40 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:47:25.960Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484a40
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetCurrentHealth (0x00484a40, 170 bytes, __thiscall, 2 stack args, ret 0x8) implements the NWScript VM command handler that pops an object ID, reads the target world object's current health float at +0x478, truncates it to an integer, and pushes the result onto the script stack.
 * 
 * Parameters & object layout:
 * - nCommandId, nParameters: standard Aurora VM command signature (unused).
 * - CGameApp: CVirtualMachine* m_pVirtualMachine (+0x9C, via GetVirtualMachine()), CGameServer* m_pServer (+0xA0, via GetServer()).
 * - CGameObject: vtable slot 6 (+0x18) virtual CWorldObject* AsWorldObject().
 * - CWorldObject: float m_fCurrentHealth (+0x478), float m_fMaxHealth (+0x48C).
 * 
 * Algorithm & side effects:
 * 1. Caches pVM = g_pGameApp->GetVirtualMachine(), initializes nResult = 0, and pops oidTarget via StackPopObject(&oidTarget), returning -100 (0xFFFFFF9C) on stack underflow.
 * 2. Resolves pObj = GetServer()->GetGameObject(CObjectID(oidTarget)). If pObj != NULL, checks pObj->AsWorldObject(): when non-NULL, truncates m_fCurrentHealth (+0x478) to int; otherwise explicitly sets nResult = 0.
 * 3. Pushes nResult via StackPushInteger and returns 0 on success or -99 (0xFFFFFF9D) on stack overflow.
 * 
 * Compiler codegen:
 * - MSVC 7.1 (/G7) emits an inline x87 truncation sequence (`fnstcw; movzx; or ah, 0xc; fldcw; fistp; fldcw`) inside the 0xC-byte local frame, preserves `xor edi, edi` for the explicit `else { nResult = 0; }`, and uses branchless `neg/sbb/and/add` for the final return code.
 * - Paired with twin ExecuteCommandGetMaxHealth (+0x48C) at 0x00484af0.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nID;
    CObjectID(uint32_t nID) : m_nID(nID) {}
};

struct CWorldObject {
    uint8_t m_pad00[0x478];
    float m_fCurrentHealth; // +0x478
    uint8_t m_pad47C[0x10];
    float m_fMaxHealth;     // +0x48C
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual void V03(); virtual void V04(); virtual void V05();
    virtual CWorldObject* AsWorldObject(); // +0x18 (slot 6)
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
    int ExecuteCommandGetCurrentHealth(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetCurrentHealth(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;

    CVirtualMachine* pVM = g_pGameApp->GetVirtualMachine();
    int nResult = 0;
    uint32_t oidTarget;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    CGameObject* pObj = g_pGameApp->GetServer()->GetGameObject(CObjectID(oidTarget));
    if (pObj != 0) {
        if (pObj->AsWorldObject() != 0) {
            nResult = (int)pObj->AsWorldObject()->m_fCurrentHealth;
        } else {
            nResult = 0;
        }
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
