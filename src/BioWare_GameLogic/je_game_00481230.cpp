// Function: je_game_00481230
// Address:  0x00481230 (508 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:48:12.685Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481230
/*
 * Notes:
 * NWScript VM command handler `VirtualMachineCommands::ExecuteCommandGet2DAEntry(int nCommandId, int nParameters)` (508 B), implementing `Get2DAString` (0x12f), `Get2DAFloat` (0x12e), and `Get2DAInt` (0x12d).
 * 
 * Parameters & VM stack popping:
 * - Pops `nTableId` (int), `nRow` (int), and `sColumn` (12-byte `ExoString`) from `g_pClientApp->m_pScriptVM` (+0x9c). Any pop failure destroys `sColumn` and returns `-100` (`0xffffff9c`).
 * 
 * 2DA lookup & typed dispatch:
 * - Fetches the master 2DA index table (`Get2DA(0x17)`) via `g_pRules->Get2DArrays()`. If present, reads the target 2DA ID from column `"2DA"` at row `nTableId` into `nTarget2DA` (EH state 1 -> 0), then fetches `TwoDA* p2DA = g_pRules->Get2DArrays()->Get2DA(nTarget2DA)`.
 * - Dispatches on `nCommandId`:
 *   - `0x12f`: reads string entry via `GetCExoStringEntry` into local `ExoString sVal` (EH state 2 -> 0) and pushes via `StackPushString`.
 *   - `0x12e`: reads float entry (`0.0f` default) via `GetFLOATEntry` and pushes via `StackPushFloat`.
 *   - `0x12d`: reads integer entry (`0` default) via `GetINTEntry` and pushes via `StackPushInteger`.
 * - Sets return code to `-99` (`0xffffff9d`) if the VM push fails, otherwise returns `0`.
 * 
 * Codegen: inline `Get2DArrays()` aligns the `edx`/`eax` scratch phase at L60-L63.
 */

#include "je_common.h"

struct ExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    ExoString();
    ExoString(const char* szText);
    ~ExoString();
};

struct ScriptVM {
    int StackPopInteger(int32_t* pInt);
    int StackPopString(ExoString* pStr);
    int StackPushInteger(int32_t nVal);
    int StackPushFloat(float fVal);
    int StackPushString(ExoString* pStr);
};

struct TwoDA {
    int GetCExoStringEntry(int32_t nRow, const ExoString& sCol, ExoString* pOut);
    int GetFLOATEntry(int32_t nRow, const ExoString& sCol, float* pOut);
    int GetINTEntry(int32_t nRow, const ExoString& sCol, int32_t* pOut);
};

struct TwoDArrayManager {
    TwoDA* Get2DA(int32_t nIndex);
};

struct RulesSystem {
    TwoDArrayManager* m_p2DArrays;

    TwoDArrayManager* Get2DArrays() { return m_p2DArrays; }
};

struct ClientApp {
    uint8_t m_pad00[0x9c];
    ScriptVM* m_pScriptVM;
};

extern ClientApp* g_pClientApp;
extern RulesSystem* g_pRules;

struct VirtualMachineCommands {
    int ExecuteCommandGet2DAEntry(int nCommandId, int nParameters);
};

int VirtualMachineCommands::ExecuteCommandGet2DAEntry(int nCommandId, int nParameters) {
    ScriptVM* pVM = g_pClientApp->m_pScriptVM;
    int32_t nTableId = 0;
    int32_t nRow = 0;
    ExoString sColumn;

    if (!pVM->StackPopInteger(&nTableId) ||
        !pVM->StackPopInteger(&nRow) ||
        !pVM->StackPopString(&sColumn)) {
        return -100;
    }

    int nResult = 0;
    TwoDA* pIndex2DA = g_pRules->Get2DArrays()->Get2DA(0x17);
    if (pIndex2DA) {
        int32_t nTarget2DA = 0;
        {
            ExoString sColName("2DA");
            pIndex2DA->GetINTEntry(nTableId, sColName, &nTarget2DA);
        }
        TwoDA* p2DA = g_pRules->Get2DArrays()->Get2DA(nTarget2DA);
        if (nCommandId == 0x12f) {
            ExoString sVal;
            if (p2DA) {
                p2DA->GetCExoStringEntry(nRow, sColumn, &sVal);
            }
            if (!pVM->StackPushString(&sVal)) {
                nResult = -99;
            }
        } else if (nCommandId == 0x12e) {
            float fVal = 0.0f;
            if (p2DA) {
                p2DA->GetFLOATEntry(nRow, sColumn, &fVal);
            }
            if (!pVM->StackPushFloat(fVal)) {
                nResult = -99;
            }
        } else if (nCommandId == 0x12d) {
            int32_t nVal = 0;
            if (p2DA) {
                p2DA->GetINTEntry(nRow, sColumn, &nVal);
            }
            if (!pVM->StackPushInteger(nVal)) {
                nResult = -99;
            }
        }
    }

    return nResult;
}
