// Function: je_game_0048eda0
// Address:  0x0048eda0 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:08:04.499Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048eda0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetLocationComponent (0x0048eda0, 171 bytes, __thiscall, 2 stack args, ret 0x8) implements the NWScript VM commands GetPositionFromLocation (0xDF) and GetFacingFromLocation (0xE1), extracting either the 3D position vector or the facing angle in degrees from a popped CScriptLocation engine structure.
 * 
 * Parameters & object layout:
 * - nCommandId (int, [esp+4]): 0xDF pushes pLoc->m_vPosition; 0xE1 pushes atan2(m_fOrientY, m_fOrientX) * 57.29578f.
 * - nParameters (int, [esp+8]): parameter count (unused).
 * - CScriptLocation (engine structure type 2): Vector3 m_vPosition (+0x00), float m_fOrientX (+0x0C), float m_fOrientY (+0x10), non-trivial destructor ~CScriptLocation() (0x005e5400).
 * - CVirtualMachine: StackPopEngineStructure (0x00694bd0), StackPushFloat (0x006949c0), StackPushVector (0x00694a70).
 * 
 * Algorithm & side effects:
 * 1. Pops a CScriptLocation* via pVM->StackPopEngineStructure(2, (void**)&pLoc); returns -100 (0xFFFFFF9C) on stack underflow.
 * 2. Initializes bSuccess = 1 and dispatches on nCommandId:
 *    - 0xDF: pushes pLoc->m_vPosition via StackPushVector.
 *    - 0xE1: computes facing in degrees via atan2(m_fOrientY, m_fOrientX) * (180 / pi) and pushes via StackPushFloat.
 * 3. Destroys and frees pLoc via `delete pLoc` if non-NULL.
 * 4. Returns 0 if bSuccess != 0, else -99 (0xFFFFFF9D, VM stack overflow).
 * 
 * Compiler codegen:
 * - With `/Oi`, `atan2(y, x)` lowers inline to `fld y; fld x; fpatan` followed by `fmul 57.29578f`.
 * - MSVC 7.1 converts the final status return to branchless `neg/sbb/and 0x63/add -99`.
 */

#include "je_common.h"
#include <math.h>

struct CScriptLocation {
    Vector3 m_vPosition; // +0x00
    float m_fOrientX;    // +0x0C
    float m_fOrientY;    // +0x10

    ~CScriptLocation();
};

struct CVirtualMachine {
    int StackPopEngineStructure(int nStructType, void** ppStruct);
    int StackPushFloat(float fValue);
    int StackPushVector(Vector3 vValue);
};

struct CGameApp {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine; // +0x9C

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
};

extern CGameApp* g_pGameApp;

struct CNWVirtualMachineCommands {
    int ExecuteCommandGetLocationComponent(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetLocationComponent(int nCommandId, int nParameters) {
    (void)nParameters;

    CVirtualMachine* pVM = g_pGameApp->GetVirtualMachine();
    CScriptLocation* pLoc;
    if (!pVM->StackPopEngineStructure(2, reinterpret_cast<void**>(&pLoc))) {
        return -100;
    }

    int bSuccess = 1;
    switch (nCommandId) {
        case 0xDF:
            bSuccess = pVM->StackPushVector(pLoc->m_vPosition);
            break;
        case 0xE1:
            bSuccess = pVM->StackPushFloat((float)atan2(pLoc->m_fOrientY, pLoc->m_fOrientX) * 57.29578f);
            break;
    }

    delete pLoc;

    if (!bSuccess) {
        return -99;
    }
    return 0;
}
