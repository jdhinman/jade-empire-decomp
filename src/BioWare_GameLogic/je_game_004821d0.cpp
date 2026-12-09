// Function: je_game_004821d0
// Address:  0x004821d0 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:46:23.543Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004821d0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetPlaceableFlag (0x004821d0, 170 bytes, __thiscall, 2 stack args, ret 0x8) implements two NWScript virtual machine command IDs (0x155 and 0x157) that query byte flags on a placeable game object.
 * 
 * Parameters & object layout:
 * - nCommandId (int, [esp+4]): VM command ID; 0x155 reads byte +0x847 (m_bLocked) and 0x157 reads byte +0x846 (m_bUseable).
 * - nParameters (int, [esp+8]): parameter count (unused).
 * - CGameApp: CVirtualMachine* m_pVirtualMachine (+0x9C, via GetVirtualMachine()), CGameServer* m_pServer (+0xA0, via GetServer()).
 * - CGameObject: vtable slot 10 (+0x28) virtual CPlaceableObject* AsPlaceable().
 * - CPlaceableObject: uint8_t m_bUseable (+0x846), uint8_t m_bLocked (+0x847).
 * 
 * Algorithm & side effects:
 * 1. Caches pVM = g_pGameApp->GetVirtualMachine(), initializes nResult = -1, and pops oidTarget via StackPopObject(&oidTarget), returning -100 (0xFFFFFF9C) on stack underflow.
 * 2. Resolves pObj = GetServer()->GetGameObject(CObjectID(oidTarget)). If non-NULL and pObj->AsPlaceable() != NULL, dispatches on nCommandId to zero-extend either byte +0x847 (0x155) or byte +0x846 (0x157) into nResult; otherwise leaves nResult as -1.
 * 3. Pushes nResult via StackPushInteger and returns 0 on success or -99 (0xFFFFFF9D) on stack overflow.
 * 
 * Compiler codegen:
 * - MSVC 7.1 converts the final boolean push check into branchless arithmetic (`neg eax; sbb eax, eax; and eax, 0x63; add eax, -99`), and caches pVM in EBX across the function while constructing the temporary CObjectID in the second 4-byte slot of the 0x8-byte stack frame.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nID;
    CObjectID(uint32_t nID) : m_nID(nID) {}
};

struct CPlaceableObject {
    uint8_t m_pad00[0x846];
    uint8_t m_bUseable; // +0x846
    uint8_t m_bLocked;  // +0x847
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08();
    virtual void V09();
    virtual CPlaceableObject* AsPlaceable(); // +0x28 (slot 10)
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
    int ExecuteCommandGetPlaceableFlag(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetPlaceableFlag(int nCommandId, int nParameters) {
    (void)nParameters;

    CVirtualMachine* pVM = g_pGameApp->GetVirtualMachine();
    int nResult = -1;
    uint32_t oidTarget;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    CGameObject* pObj = g_pGameApp->GetServer()->GetGameObject(CObjectID(oidTarget));
    if (pObj != 0 && pObj->AsPlaceable() != 0) {
        if (nCommandId == 0x155) {
            nResult = pObj->AsPlaceable()->m_bLocked;
        } else if (nCommandId == 0x157) {
            nResult = pObj->AsPlaceable()->m_bUseable;
        }
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
