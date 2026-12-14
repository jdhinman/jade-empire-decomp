// Function: je_game_00491210
// Address:  0x00491210 (179 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:04:10.288Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00491210
/*
 * Notes:
 * CVirtualMachineCmdImplementer::ExecuteCommandSetPlayerTableValue implements an NWScript command that pops a 2DA row index and a parameter integer from the VM stack, looks up column 0 of 2DA table 0x37, and forwards the resolved value and parameter to a sub-component on the active player creature.
 * 
 * Subsystem & Parameters:
 * - Part of the NWScript VM command implementer subsystem (CVirtualMachineCmdImplementer, __thiscall, cleans 8 bytes via ret 0x8).
 * - Takes int nCommandId and int nParameters; returns 0 on success or -100 (0xFFFFFF9C) on VM stack pop failure.
 * 
 * Key Struct Layout & Offsets:
 * - Global g_pAppManager (+0x9C -> CVirtualMachine*, +0xA0 -> CClientExoApp*).
 * - Global g_pRules (+0x00 -> C2DARules*), where GetTable(0x37) returns C2DA*.
 * - CGameCreature::m_SkillComponent resides at offset +0x1184 and exposes SetEntryValue(int nValue, int nFlag).
 * 
 * Algorithm & Side Effects:
 * - Pops nRowIndex and nParam2 via StackPopInteger; if either fails, returns -100.
 * - Fetches 2DA table 0x37 and queries column 0 of row nRowIndex via GetINTEntry, defaulting to 0 if the lookup fails.
 * - If GetActivePlayerCreature() is non-null, calls SetEntryValue(nResolved, nParam2) on the creature's component at +0x1184.
 * 
 * Compiler Codegen Notes:
 * - Holding the return code in a local int nResult = 0 across the if/else causes MSVC 7.1 (/O2) to allocate edi = 0 in the prologue and reuse it for both push edi (column 0) and mov eax, edi on return, while the ternary GetINTEntry(...) ? nTableValue : 0 emits the branchless neg/sbb/and sequence, matching all 55 instructions identically.
 */

class C2DA {
public:
    int GetINTEntry(int nRow, int nCol, int* pOutValue);
};

class C2DARules {
public:
    C2DA* GetTable(int nTableId);
};

struct CRules {
    C2DARules* m_p2DARules;
};

class CCreatureSkillComponent {
public:
    void SetEntryValue(int nValue, int nFlag);
};

class CGameCreature {
public:
    unsigned char m_pad00[0x1184];
    CCreatureSkillComponent m_SkillComponent;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
};

class CClientExoApp {
public:
    CGameCreature* GetActivePlayerCreature();
};

struct CAppManager {
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientExoApp;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;
extern CRules* g_pRules;

class CVirtualMachineCmdImplementer {
public:
    int ExecuteCommandSetPlayerTableValue(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandSetPlayerTableValue(int nCommandId, int nParameters)
{
    int nRowIndex;
    int nParam2;
    int nResult = 0;
    if (!g_pAppManager->GetVirtualMachine()->StackPopInteger(&nRowIndex) ||
        !g_pAppManager->GetVirtualMachine()->StackPopInteger(&nParam2))
    {
        nResult = -100;
    }
    else
    {
        int nRow = nRowIndex;
        C2DA* p2DA = g_pRules->m_p2DARules->GetTable(0x37);
        int nTableValue;
        int nResolved = p2DA->GetINTEntry(nRow, 0, &nTableValue) ? nTableValue : 0;

        if (g_pAppManager->GetClientExoApp()->GetActivePlayerCreature() != 0)
        {
            CGameCreature* pCreature = g_pAppManager->GetClientExoApp()->GetActivePlayerCreature();
            pCreature->m_SkillComponent.SetEntryValue(nResolved, nParam2);
        }
    }
    return nResult;
}
