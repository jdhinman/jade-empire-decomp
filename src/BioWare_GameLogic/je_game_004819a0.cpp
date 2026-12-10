// Function: je_game_004819a0
// Address:  0x004819a0 (119 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:20:40.565Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004819a0
/*
 * Notes:
 * Implements a NWScript virtual machine command (`CVirtualMachineCmdImplementer::ExecuteCommandGetCreatureProperty`) that pops an object identifier from the script stack, resolves the corresponding creature entity, reads a cached integer property from its stat block, and pushes the value back onto the VM stack.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CVirtualMachineCmdImplementer*`): Script command implementer; takes `(int nCmdId, int nNumParams)` (`ret 0x8`).
 * - `g_pRules`: Global rules/manager pointer (`+0x9C` = `CVirtualMachine* m_pVM`, `+0xA0` = `CWorldObjectLookup* m_pWorld`).
 * - `CCreatureEntity`: Creature object with stat block pointer `m_pStats` at `+0x620`.
 * - `CCreatureStatBlock`: Stat block holding the queried integer property `m_nPropertyValue` at `+0x108`.
 * 
 * Algorithm & Edge Cases:
 * 1. Pops an object ID via `m_pVM->StackPopObject(&nObjId)`; returns VM error `-100` (`0xFFFFFF9C`) on stack underflow.
 * 2. Resolves the creature via `m_pWorld->GetCreatureById(&objId)`. If non-null, reads `pCreature->m_pStats->m_nPropertyValue`; otherwise defaults to `-1`.
 * 3. Pushes the integer result via `m_pVM->StackPushInteger(nResult)`, returning `0` on success or `-99` (`0xFFFFFF9D`) on stack overflow.
 */

#include "je_common.h"

struct CObjectId {
    unsigned int m_nId;
};

struct CCreatureStatBlock {
    unsigned char m_pad00[0x108];
    int m_nPropertyValue;
};

struct CCreatureEntity {
    unsigned char m_pad00[0x620];
    CCreatureStatBlock* m_pStats;
};

class CWorldObjectLookup {
public:
    CCreatureEntity* GetCreatureById(const CObjectId* pId);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pOutId);
    int StackPushInteger(int nValue);
};

class CGameRules {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVM;
    CWorldObjectLookup* m_pWorld;
};

extern CGameRules* g_pRules;

class CVirtualMachineCmdImplementer {
public:
    int ExecuteCommandGetCreatureProperty(int nCmdId, int nNumParams);
};

int CVirtualMachineCmdImplementer::ExecuteCommandGetCreatureProperty(int nCmdId, int nNumParams) {
    CVirtualMachine* pVM = g_pRules->m_pVM;
    unsigned int nObjId;
    int nResult = -1;
    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }
    CObjectId objId;
    objId.m_nId = nObjId;
    CWorldObjectLookup* pWorld = g_pRules->m_pWorld;
    CCreatureEntity* pCreature = pWorld->GetCreatureById(&objId);
    if (pCreature != 0) {
        nResult = pCreature->m_pStats->m_nPropertyValue;
    }
    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
