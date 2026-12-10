// Function: je_game_00492060
// Address:  0x00492060 (119 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:22:26.310Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00492060
/*
 * Notes:
 * Implements a NWScript virtual machine command (`CVirtualMachineCmdImplementer::ExecuteCommandStartScriptEffect`, `0x00492060`) that pops an object identifier and two integer arguments from the script stack and dispatches a global effect/event trigger helper with fixed default flag parameters.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CVirtualMachineCmdImplementer*`): Script command implementer; takes `(int nCmdId, int nNumParams)` (`ret 0x8`).
 * - `g_pRules`: Global rules singleton holding `CVirtualMachine* m_pVM` at `+0x9C`.
 * - `CObjectId`: 4-byte wrapper containing `unsigned int m_nId`.
 * - `TriggerScriptEffect` (`__cdecl`): External 7-argument engine routine invoked with `(nParam1, objId, 0, nParam2, 1, 0, 1)`.
 * 
 * Algorithm & Edge Cases:
 * 1. Caches `CVirtualMachine* pVM = g_pRules->m_pVM`.
 * 2. Sequentially pops `nObjId` (`StackPopObject`), `nParam1` (`StackPopInteger`), and `nParam2` (`StackPopInteger`). If any pop fails, returns VM error `-100` (`0xFFFFFF9C`) immediately.
 * 3. Wraps `nObjId` into `CObjectId` and calls `TriggerScriptEffect(nParam1, objId, 0, nParam2, 1, 0, 1)`, then returns `0` (success).
 */

#include "je_common.h"

struct CObjectId {
    unsigned int m_nId;
    inline CObjectId(unsigned int nId) : m_nId(nId) {}
    inline CObjectId(const CObjectId& o) : m_nId(o.m_nId) {}
};

extern "C" void __cdecl TriggerScriptEffect(int nParam1, CObjectId objId, int nArg3, int nParam2, int nArg5, int nArg6, int nArg7);

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pOutId);
    int StackPopInteger(int* pOutVal);
};

class CGameRules {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVM;
};

extern CGameRules* g_pRules;

class CVirtualMachineCmdImplementer {
public:
    int ExecuteCommandStartScriptEffect(int nCmdId, int nNumParams);
};

int CVirtualMachineCmdImplementer::ExecuteCommandStartScriptEffect(int nCmdId, int nNumParams) {
    CVirtualMachine* pVM = g_pRules->m_pVM;
    int nParam2;
    unsigned int nObjId;
    int nParam1;
    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nParam1)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nParam2)) {
        return -100;
    }
    TriggerScriptEffect(nParam1, CObjectId(nObjId), 0, nParam2, 1, 0, 1);
    return 0;
}
