// Function: je_game_0047f2f0
// Address:  0x0047f2f0 (369 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:57:31.041Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047f2f0
/*
 * Notes:
 * Role & Subsystem:
 * CVirtualMachineCommands::ExecuteApplyStatusValue is an NWScript command handler in BioWare's game logic layer (BioWare_GameLogic / scripting VM commands). It pops an integer value and target object ID from the virtual machine stack and applies that value either to the specified game object or to all area creatures plus the primary player when the target ID is the broadcast sentinel 0xffffffff.
 * 
 * Parameters & Key Struct Layout:
 * - this (CVirtualMachineCommands*, ecx): Script command dispatcher (unused inside body).
 * - nCommandId, nNumParams (int): Standard NWScript command handler signature (ret 0x8).
 * - Global g_pAppManager (CAppManager*): Exposes CVirtualMachine* (+0x9c) and CClientExoApp* (+0xa0) via inline GetClientExoApp().
 * - CClientExoApp: +0x11c m_nAreaFlags, masked with g_nAreaBitsMask (0x07f80000) and shifted right by g_nAreaBitsShift (19) to extract the current area ID.
 * - CGameObject: vtable +0x88 returns CStatusComponent*, which exposes ApplyScriptValue(int).
 * 
 * Algorithm & Side Effects:
 * 1. Pops nValue via StackPopInt(&nValue) and oidTarget via StackPopObject(&oidTarget); returns -100 (0xffffff9c) if either pop fails.
 * 2. When oidTarget != 0xffffffff, copies oidTarget to oidLookup, looks up CGameObject* via FindObject(&oidLookup), and calls pObj->GetStatusComponent()->ApplyScriptValue(nValue) if non-null.
 * 3. When oidTarget == 0xffffffff, computes nTotal = GetAreaObjectCount(nAreaId, 2, 1) + GetAreaObjectCount(nAreaId, 2, 0), loops i from 0 to nTotal - 1 applying the value to each non-null creature returned by GetAreaCreatureByIndex(i) (recomputing nTotal each iteration), and finally applies the value to GetPrimaryPlayer().
 * 4. Returns 0 on success.
 * 
 * Compiler Codegen Details:
 * Separating the two StackPop failure checks keeps the -100 early-return epilogue inline at L16 rather than sinking it to the function tail, and routing client lookups through inline CAppManager::GetClientExoApp() snaps the L24..L34 scratch register phase (eax/ecx/edx) to match all 119 instructions under MSVC 7.1 (/O2 /G7).
 */

class CStatusComponent {
public:
    void ApplyScriptValue(int nVal);
};

class CGameObject {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual CStatusComponent* GetStatusComponent();
};

class CVirtualMachine {
public:
    int StackPopInt(int* pOut);
    int StackPopObject(unsigned long* pOut);
};

extern const unsigned long g_nAreaBitsMask;
extern const unsigned long g_nAreaBitsShift;

class CClientExoApp {
public:
    int m_nPad0[71];
    unsigned long m_nAreaFlags;

    CGameObject* FindObject(unsigned long* pOid);
    unsigned long GetAreaObjectCount(unsigned long nAreaId, int nType, int bFlag);
    CGameObject* GetAreaCreatureByIndex(unsigned long nIndex);
    CGameObject* GetPrimaryPlayer();
};

class CAppManager {
public:
    int m_nPad0[39];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientApp;
    CClientExoApp* GetClientExoApp() { return m_pClientApp; }
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteApplyStatusValue(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteApplyStatusValue(int nCommandId, int nNumParams) {
    int nValue;
    unsigned long oidTarget;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInt(&nValue)) {
        return -100;
    }
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    if (oidTarget != 0xffffffff) {
        unsigned long oidLookup = oidTarget;
        CGameObject* pObj = g_pAppManager->GetClientExoApp()->FindObject(&oidLookup);
        if (pObj != 0) {
            pObj->GetStatusComponent()->ApplyScriptValue(nValue);
        }
        return 0;
    }

    unsigned long i = 0;
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    unsigned long nAreaId = (pClient->m_nAreaFlags & g_nAreaBitsMask) >> g_nAreaBitsShift;
    unsigned long nTotal = pClient->GetAreaObjectCount(nAreaId, 2, 1) + pClient->GetAreaObjectCount(nAreaId, 2, 0);
    while (i < nTotal) {
        CGameObject* pObj = g_pAppManager->GetClientExoApp()->GetAreaCreatureByIndex(i);
        if (pObj != 0) {
            pObj->GetStatusComponent()->ApplyScriptValue(nValue);
        }
        ++i;
        pClient = g_pAppManager->GetClientExoApp();
        nAreaId = (pClient->m_nAreaFlags & g_nAreaBitsMask) >> g_nAreaBitsShift;
        nTotal = pClient->GetAreaObjectCount(nAreaId, 2, 1) + pClient->GetAreaObjectCount(nAreaId, 2, 0);
    }

    g_pAppManager->GetClientExoApp()->GetPrimaryPlayer()->GetStatusComponent()->ApplyScriptValue(nValue);
    return 0;
}
