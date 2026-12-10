// Function: je_game_00487ee0
// Address:  0x00487ee0 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:44:36.794Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487ee0
/*
 * Notes:
 * CVirtualMachineCmdImplementer::ExecuteCommandGetSelfStat (VA 0x00487ee0, 111 bytes, BioWare_GameLogic.cpp) implements a zero-argument NWScript VM command that resolves the calling script's `OBJECT_SELF` creature and pushes an integer stat field from its sub-stats object onto the VM stack.
 * 
 * Parameters & Layout:
 * - `this` (ECX): `CVirtualMachineCmdImplementer` with `CObjectId m_oidObjectSelf` at +0x08.
 * - `nCommandId`, `nParameters` (stack +0x04/+0x08, `ret 0x8`): Standard NWScript command dispatch arguments.
 * - `g_pAppManager`: `m_pVirtualMachine` (+0x9C) and `m_pClientExoApp` (+0xA0).
 * - `CGameObject` virtuals: `IsCreature()` (+0x64) and `GetSubStats()` (+0x7C) returning `CObjectSubStats*` (`m_nStatValue` at +0x50).
 * 
 * Algorithm & Side Effects:
 * 1. Fetches `pVM = g_pAppManager->m_pVirtualMachine`, copies `m_oidObjectSelf`, and calls `g_pAppManager->m_pClientExoApp->GetGameObject(oid)` (0x461950).
 * 2. Defaults `nResult = -1`. If `pObj != 0 && pObj->IsCreature()`, calls `pObj->GetSubStats()` and reads `m_nStatValue` (+0x50) if non-null (otherwise `-1`).
 * 3. Pushes `nResult` via `CVirtualMachine::StackPushInteger` (0x694940), returning `0` on success or `-99` (`0xFFFFFF9D`) on stack overflow.
 * 
 * Modding & Codegen Notes:
 * Caching `pApp = g_pAppManager->m_pClientExoApp` before initializing `nResult = -1` matches MSVC 7.1's exact prologue scheduling (`mov [esp+8], ecx; mov eax, [eax+0xa0]; push edi; mov ecx, eax`).
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
};

struct CObjectSubStats {
    unsigned char m_pad00[0x50];
    int m_nStatValue;
};

class CGameObject {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60();
    virtual int IsCreature();
    virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78();
    virtual CObjectSubStats* GetSubStats();
};

class CClientExoApp {
public:
    CGameObject* GetGameObject(const CObjectId& oid);
};

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCmdImplementer {
public:
    unsigned char m_pad00[0x08];
    CObjectId m_oidObjectSelf;

    int ExecuteCommandGetSelfStat(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandGetSelfStat(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CObjectId oid = m_oidObjectSelf;
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    int nResult = -1;
    CGameObject* pObj = pApp->GetGameObject(oid);
    if (pObj && pObj->IsCreature()) {
        if (pObj->GetSubStats()) {
            nResult = pObj->GetSubStats()->m_nStatValue;
        } else {
            nResult = -1;
        }
    }
    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
