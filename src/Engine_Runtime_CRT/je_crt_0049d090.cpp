// Function: je_crt_0049d090
// Address:  0x0049d090 (246 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:59:41.318Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049d090
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetStyleRank (NWScript virtual machine command handler / creature combat-style subsystem) pops a target object ID, style identifier, and integer rank/value from the script VM stack and updates any matching style entry on the target creature.
 * 
 * Parameters & Key Struct Offsets:
 * - nCommandId, nParameters: standard ExecuteCommand handler arguments (unused, stdcall/thiscall ret 0x8).
 * - CAppManager: +0x9C m_pVirtualMachine (CVirtualMachine*), +0xA0 m_pServerExoApp (CServerExoApp*).
 * - CServerCreature: +0x464 m_aStyles (CStyleEntryList with element count at +0x00), +0x588 m_pStatsComponent; virtual +0x94 IsPlayerCreature().
 * - CGameObject: virtual +0x18 AsCreature().
 * - CStyleEntry: +0x00 m_nStyleId.
 * 
 * Algorithm & Side Effects:
 * 1. Pops oidTarget (StackPopObject), nStyleId (StackPopInteger), and nRank (StackPopInteger) from the VM stack. Returns -100 (0xFFFFFF9C, VM stack error) if any pop fails.
 * 2. Resolves oidTarget via CServerExoApp::GetGameObject(CObjectId(oidTarget)) and casts to CServerCreature via virtual slot +0x18.
 * 3. If the creature exists, iterates i = 0..m_aStyles.m_nCount-1. For each entry where pStyle->m_nStyleId == nStyleId, calls SetStyleRank(pStyle, nRank), refreshes the entry via RefreshStats(), and if the creature is player-controlled and has a non-null m_pStatsComponent, calls NotifyStatsChanged(0).
 * 4. Always returns 0 on normal completion (even if the object/creature is missing or no style matched).
 * 
 * Compiler Codegen Notes:
 * Inline CAppManager::GetVirtualMachine()/GetServerExoApp() getters plus nested if (pObj) / if (pCreature) guards reproduce exact shrink-wrapping of edi, ebx, and ebp as well as the 0x10-byte stack frame layout (oidTarget at +0x4, CObjectId temp at +0x8, nStyleId at +0xC, nRank at +0x10).
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
    CObjectId(uint32_t nId) : m_nId(nId) {}
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pOutValue);
    int32_t StackPopObject(uint32_t* pOutObjectId);
};

class CStyleEntry {
public:
    int32_t m_nStyleId;

    void RefreshStats();
};

class CStyleEntryList {
public:
    int32_t m_nCount;

    CStyleEntry*& GetEntry(int32_t nIndex);
};

class CServerCreature {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36();
    virtual int32_t IsPlayerCreature();

    uint8_t m_pad04[0x460];
    CStyleEntryList m_aStyles;
    uint8_t m_pad468[0x120];
    void* m_pStatsComponent;

    void SetStyleRank(CStyleEntry* pStyle, int32_t nRank);
    void NotifyStatsChanged(int32_t bImmediate);
};

class CGameObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05();
    virtual CServerCreature* AsCreature();
};

class CServerExoApp {
public:
    CGameObject* GetGameObject(const CObjectId& oid);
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
    int32_t ExecuteCommandSetStyleRank(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandSetStyleRank(int32_t nCommandId, int32_t nParameters) {
    uint32_t oidTarget;
    int32_t nStyleId;
    int32_t nRank;

    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    if (!pVM->StackPopObject(&oidTarget) ||
        !pVM->StackPopInteger(&nStyleId) ||
        !pVM->StackPopInteger(&nRank)) {
        return -100;
    }

    CGameObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(CObjectId(oidTarget));
    if (pObj) {
        CServerCreature* pCreature = pObj->AsCreature();
        if (pCreature) {
            for (int32_t i = 0; i < pCreature->m_aStyles.m_nCount; ++i) {
                CStyleEntry* pStyle = pCreature->m_aStyles.GetEntry(i);
                if (pStyle->m_nStyleId == nStyleId) {
                    pCreature->SetStyleRank(pStyle, nRank);
                    pStyle->RefreshStats();
                    if (pCreature->IsPlayerCreature() && pCreature->m_pStatsComponent) {
                        pCreature->NotifyStatsChanged(0);
                    }
                }
            }
        }
    }

    return 0;
}
