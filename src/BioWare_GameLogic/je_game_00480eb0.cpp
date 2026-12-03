// Function: je_game_00480eb0
// Address:  0x00480eb0 (606 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:04:18.572Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00480eb0
/*
 * Notes:
 * CNWVirtualMachineCommands::sub_00480eb0 (BioWare_GameLogic.cpp) implements the NWScript virtual machine command handler for reading typed entries from 2DA tables via an indirection lookup through master 2DA table ID 0x17 (23). It pops three integer arguments from the script VM stack (g_pAppManager->m_pVM at offset +0x9c): table row index (nTable), target row (nRow), and target column (nCol). If any stack pop fails, it immediately returns -100 (0xffffff9c, script stack underflow). Otherwise it initializes the return status nRetVal to 0 and fetches master table 0x17 via g_pResGlobals->Get2DAManager()->Get2DA(0x17) (offset +0x0). If the master table is missing, it logs an error through g_pAppManager->m_pLogger (offset +0x8) with source line 0x1b72 (7026) and returns -99 (0xffffff9d). When present, it resolves the target table ID (nTableId) from the master table using a scoped 12-byte CScriptString column key, loads the target C2DATable, and dispatches on nCommandId: 0x35b (859) reads a string via the polymorphic subobject at C2DATable+0x1c (vtable slot +0xc) and pushes it with StackPushString; 0x35c (860) reads a float via GetFLOATEntry and pushes it with StackPushFloat; 0x35d (861) reads an int via GetINTEntry and pushes it with StackPushInteger. If the target table pointer is null, default values (empty string, 0.0f, or 0) are still pushed safely to keep the VM stack balanced; any failed push sets nRetVal = -99. Codegen notes: __thiscall member ABI with two stack args (ret 0x8) and 0x24 local frame; MSVC .NET 2003 /EHsc shares the 12-byte stack slot at -0x18 between the scoped lookup key (SEH state 0) and the 0x35b output string (SEH state 1), reuses the dead nCommandId parameter slot (+0x8) for float fVal, and requires the inline Get2DAManager() getter so the manager dereference is evaluated into edx ahead of nTableId in eax.
 */

#include "je_common.h"

struct CScriptString {
    char* m_pText;
    uint32_t m_nLength;
    uint32_t m_nAlloc;
    CScriptString();
    CScriptString(const char* szText);
    ~CScriptString();
};

struct CVirtualMachine {
    int32_t StackPopInteger(int32_t* pValue);
    int32_t StackPushInteger(int32_t nValue);
    int32_t StackPushFloat(float fValue);
    int32_t StackPushString(const CScriptString& sValue);
};

struct CErrorLogger {
    void LogError(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CAppManager {
    uint8_t m_pad00[0x8];
    CErrorLogger* m_pLogger;
    uint8_t m_pad0c[0x90];
    CVirtualMachine* m_pVM;
};

struct C2DAStringInterface {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual int32_t GetStringEntry(int32_t nRow, int32_t nCol, CScriptString* pOut);
};

struct C2DATable {
    uint8_t m_pad00[0x1c];
    C2DAStringInterface m_stringIf;
    int32_t GetINTEntryByColName(int32_t nRow, const CScriptString& sCol, int32_t* pOut);
    int32_t GetFLOATEntry(int32_t nRow, int32_t nCol, float* pOut);
    int32_t GetINTEntry(int32_t nRow, int32_t nCol, int32_t* pOut);
};

struct C2DAManager {
    C2DATable* Get2DA(int32_t nTableId);
};

struct CResourceGlobals {
    C2DAManager* m_p2DAManager;
    C2DAManager* Get2DAManager() { return m_p2DAManager; }
};
extern CAppManager* g_pAppManager;
extern CResourceGlobals* g_pResGlobals;

class CNWVirtualMachineCommands {
public:
    int32_t sub_00480eb0(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::sub_00480eb0(int32_t nCommandId, int32_t nParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVM;
    int32_t nTable = 0;
    int32_t nRow = 0;
    int32_t nCol = 0;

    if (!pVM->StackPopInteger(&nTable) ||
        !pVM->StackPopInteger(&nRow) ||
        !pVM->StackPopInteger(&nCol))
    {
        return -100;
    }

    int32_t nRetVal = 0;
    C2DATable* pMaster = g_pResGlobals->Get2DAManager()->Get2DA(0x17);
    if (pMaster != 0)
    {
        int32_t nTableId = 0;
        { CScriptString sCol("Label"); pMaster->GetINTEntryByColName(nTable, sCol, &nTableId); }
        C2DATable* pTable = g_pResGlobals->Get2DAManager()->Get2DA(nTableId);

        if (nCommandId == 0x35b)
        {
            CScriptString sVal;
            if (pTable != 0)
            {
                pTable->m_stringIf.GetStringEntry(nRow, nCol, &sVal);
            }
            if (!pVM->StackPushString(sVal))
            {
                nRetVal = -99;
            }
        }
        else if (nCommandId == 0x35c)
        {
            float fVal = 0.0f;
            if (pTable != 0)
            {
                pTable->GetFLOATEntry(nRow, nCol, &fVal);
            }
            if (!pVM->StackPushFloat(fVal))
            {
                nRetVal = -99;
            }
        }
        else if (nCommandId == 0x35d)
        {
            int32_t nVal = 0;
            if (pTable != 0)
            {
                pTable->GetINTEntry(nRow, nCol, &nVal);
            }
            if (!pVM->StackPushInteger(nVal))
            {
                nRetVal = -99;
            }
        }
    }
    else
    {
        g_pAppManager->m_pLogger->LogError(0x1b72, "file", "msg");
        nRetVal = -99;
    }
    return nRetVal;
}
