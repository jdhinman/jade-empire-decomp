// Function: je_game_0047d420
// Address:  0x0047d420 (256 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:11:01.732Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047d420
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandActionWait (0x0047D420) implements the NWScript ActionWait() virtual machine command handler, popping a float duration (and optional integer maximum duration) from the script stack and queueing action type 0x0E onto the executing script object.
 * 
 * Parameters (thiscall):
 * - this (ECX): CNWVirtualMachineCommands* command dispatcher instance.
 * - nCommandId ([esp+4]): int32_t VM command ID.
 * - nParameters ([esp+8]): int32_t script parameter count (1 for duration only, > 1 when optional integer cap is supplied).
 * 
 * Key Structure Offsets:
 * - CNWVirtualMachineCommands + 0x04: int32_t m_bInScriptContext (must equal 1 to enqueue the action).
 * - CNWVirtualMachineCommands + 0x08: CObjectId m_oidObjectRunScript (executing script object ID).
 * - CAppManager + 0x9C: CVirtualMachine* m_pVirtualMachine.
 * - CAppManager + 0xA0: CServerExoApp* m_pServerExoApp (`GetGameObjectChecked` at 0x004610B0 returning status compared against `g_nObjectLookupOk` at 0x006E8470).
 * - CGameObject vtable + 0x7C: CServerObject* AsServerObject(); `CServerObject + 0xA8`: `int32_t m_bCanQueueActions`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nMaxDuration = 0x7FFFFFFF` and pops `float fSeconds` via `StackPopFloat`; returns -100 (0xFFFFFF9C) on failure.
 * 2. If `nParameters > 1`, pops `int32_t nMaxDuration` via `StackPopInteger` (returning -100 on failure) and resets non-positive values (`<= 0`) to `0x7FFFFFFF`.
 * 3. If `m_bInScriptContext == 1`, looks up `m_oidObjectRunScript` via `GetGameObjectChecked(oidSelf, &pObj)`. When the lookup succeeds and `pObj->AsServerObject()` is non-null with `m_bCanQueueActions != 0`, calls `pObj->AddAction(0x0E, 0xFFFF, 2, &fSeconds, 1, &nMaxDuration, 0...0)` (20 trailing zeroes).
 * 4. Returns 0.
 * 
 * Compiler Codegen Notes:
 * Declaring `CGameObject* pObj` at function scope places `pObj` at `[esp+0xC]` (`-0x8`) while `oidSelf` reuses the dead `nParameters` stack slot (`+0xC`). Copying `pObj` into a local `pCheck` for the two `AsServerObject()` checks caches `pCheck` in `esi` while `pObj->AddAction` reloads `pObj` from `[esp+0x60]`.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
};

extern uint8_t g_nObjectLookupOk;

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pValue);
    int32_t StackPopFloat(float* pValue);
};

class CServerObject {
public:
    uint8_t m_pad00[0xA8];
    int32_t m_bCanQueueActions;
};

class CGameObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30();
    virtual CServerObject* AsServerObject();

    void AddAction(int32_t nActionId, int32_t nGroupId,
                   int32_t nType1, void* pParam1,
                   int32_t nType2, void* pParam2,
                   int32_t p01, int32_t p02, int32_t p03, int32_t p04, int32_t p05,
                   int32_t p06, int32_t p07, int32_t p08, int32_t p09, int32_t p10,
                   int32_t p11, int32_t p12, int32_t p13, int32_t p14, int32_t p15,
                   int32_t p16, int32_t p17, int32_t p18, int32_t p19, int32_t p20);
};

class CServerExoApp {
public:
    uint8_t GetGameObjectChecked(const CObjectId& oid, CGameObject** ppOutObj);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    uint8_t m_pad00[0x04];
    int32_t m_bInScriptContext;
    CObjectId m_oidObjectRunScript;

    int32_t ExecuteCommandActionWait(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandActionWait(int32_t nCommandId, int32_t nParameters) {
    int32_t nMaxDuration = 0x7FFFFFFF;
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    float fSeconds;
    CGameObject* pObj;

    if (!pVM->StackPopFloat(&fSeconds)) {
        return -100;
    }

    if (nParameters > 1) {
        if (!pVM->StackPopInteger(&nMaxDuration)) {
            return -100;
        }
        if (nMaxDuration <= 0) {
            nMaxDuration = 0x7FFFFFFF;
        }
    }

    if (m_bInScriptContext == 1) {
        CObjectId oidSelf = m_oidObjectRunScript;
        if (g_pAppManager->GetServerExoApp()->GetGameObjectChecked(oidSelf, &pObj) == g_nObjectLookupOk) {
            CGameObject* pCheck = pObj;
            if (pCheck->AsServerObject() && pCheck->AsServerObject()->m_bCanQueueActions) {
                pObj->AddAction(0x0E, 0xFFFF, 2, &fSeconds, 1, &nMaxDuration,
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }

    return 0;
}
