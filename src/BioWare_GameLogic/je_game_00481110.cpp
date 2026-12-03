// Function: je_game_00481110
// Address:  0x00481110 (274 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:25:27.973Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481110
/*
 * Notes:
 * ### Overview
 * `sub_00481110` (`CNWVirtualMachineCommands::ExecuteCommand2DA`) handles two related NWScript VM commands (`0x3F7` and `0x3F8`). It pops a row index, looks up a secondary 2DA table ID from master 2DA table `0x17` (table 23), resolves that target 2DA table, queries either its virtual `+0x08` method (`0x3F7`) or `+0x04` method (`0x3F8`) on its embedded `+0x1C` subobject, and pushes the resulting integer onto the VM stack.
 * 
 * ### Execution Flow
 * 1. Pops `int32_t nRow` from `g_pApp->m_p9C` (`sub_006948f0`), returning `-100` (`0xFFFFFF9C`) on underflow.
 * 2. Fetches 2DA table `0x17` via `g_p2daMgr->m_pTables->Get2DA(0x17)` (`sub_0065e030`). If null, returns `0` without pushing.
 * 3. Reads `nTableId` from row `nRow` via `GetIntEntry` (`sub_00658620`) and looks up `pTarget = Get2DA(nTableId)`.
 * 4. Defaults `nVal = 0`; if `pTarget` is non-null, calls `pTarget->m_sub1C.GetV08()` for `nCmdId == 0x3F7` or `GetV04()` for `nCmdId == 0x3F8`.
 * 5. Pushes `nVal` via `StackPushInteger` (`sub_00694940`), returning `-99` (`0xFFFFFF9D`) on failure or `0` on success.
 * 
 * ### Modding Notes
 * - If 2DA table `0x17` is missing, this handler returns `0` without pushing an integer onto the VM stack; if the secondary table `nTableId` is missing, it pushes `0`.
 */

#include "je_common.h"

struct CString0C {
    char* m_sString;
    int32_t m_nLen;
    int32_t m_nAlloc;

    CString0C(const char* s);
    ~CString0C();
};

class C2DASub {
public:
    virtual void V00();
    virtual int32_t GetV04();
    virtual int32_t GetV08();
};

struct C2DA {
    uint8_t m_pad00[0x1c];
    C2DASub m_sub1C;

    void GetIntEntry(int32_t nRow, const CString0C& sCol, int32_t* pOut);
};

struct C2DATableMgr {
    C2DA* Get2DA(int32_t nId);
};

struct C2DAManager {
    C2DATableMgr* m_pTables;
};

extern C2DAManager* g_p2daMgr;

struct CVirtualMachine {
    int32_t StackPopInteger(int32_t* pOut);
    int32_t StackPushInteger(int32_t nVal);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_p9C;
};

extern CAppManager* g_pApp;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommand2DA(int32_t nCmdId, int32_t nNumParams);
};

int32_t CNWVirtualMachineCommands::ExecuteCommand2DA(int32_t nCmdId, int32_t nNumParams) {
    CVirtualMachine* pVM = g_pApp->m_p9C;
    int32_t nRow = 0;
    if (!pVM->StackPopInteger(&nRow)) {
        return -100;
    }
    int32_t nRet = 0;
    C2DA* p2da = g_p2daMgr->m_pTables->Get2DA(0x17);
    if (p2da) {
        int32_t nTableId = 0;
        {
            CString0C sCol("Col");
            p2da->GetIntEntry(nRow, sCol, &nTableId);
        }
        C2DATableMgr* pTables = g_p2daMgr->m_pTables;
        C2DA* pTarget = pTables->Get2DA(nTableId);
        int32_t nVal = 0;
        if (pTarget) {
            if (nCmdId == 0x3f7) {
                nVal = pTarget->m_sub1C.GetV08();
            } else if (nCmdId == 0x3f8) {
                nVal = pTarget->m_sub1C.GetV04();
            }
        }
        if (!pVM->StackPushInteger(nVal)) {
            nRet = -99;
        }
    }
    return nRet;
}
