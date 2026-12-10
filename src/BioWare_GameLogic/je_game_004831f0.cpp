// Function: je_game_004831f0
// Address:  0x004831f0 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:10:14.428Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004831f0
/*
 * Notes:
 * CVirtualMachineCmdImplementer::ExecuteCommandGetEffectCreator (0x004831F0, 111 bytes, BioWare_GameLogic.cpp) implements the NWScript GetEffectCreator(effect eEffect) virtual machine command.
 * 
 * Parameters & Layout:
 * - this (CVirtualMachineCmdImplementer*): NWScript VM command implementer.
 * - nCommandId (int), nParameters (int): standard command handler parameters (cleaned via ret 0x8).
 * - CGameEffect: engine structure type 0 containing m_oidCreator (uint32_t object ID) at offset +0x18 and a non-trivial destructor ~CGameEffect().
 * - Global g_pAppManager (0x0076C924): provides m_pVirtualMachine (+0x9C) with StackPopEngineStructure and StackPushObject.
 * 
 * Algorithm & Side Effects:
 * Initializes oidCreator to OBJECT_INVALID (0xFFFFFFFF) and pops an engine structure of type 0 (effect) from the NWScript stack into pEffect. If the pop fails, returns -100 (0xFFFFFF9C). Otherwise, if pEffect is non-null, reads pEffect->m_oidCreator (+0x18), deletes pEffect (invoking ~CGameEffect() and operator delete), and pushes oidCreator onto the VM stack. Returns 0 on success or -99 (0xFFFFFF9D) if StackPushObject fails.
 * 
 * Modding & Codegen Notes:
 * Used by combat and status-effect scripts to identify the caster or source actor of an active CGameEffect. Under MSVC 7.1 /O2, the ternary return pVM->StackPushObject(oidCreator) ? 0 : -99 lowers branchlessly via neg/sbb/and 0x63/add -99.
 */

#include "je_common.h"

class CGameEffect {
public:
    unsigned char m_pad00[0x18];
    uint32_t m_oidCreator;

    ~CGameEffect();
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int nStructType, void** ppStructure);
    int StackPushObject(uint32_t oid);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCmdImplementer {
public:
    int ExecuteCommandGetEffectCreator(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandGetEffectCreator(int nCommandId, int nParameters) {
    CGameEffect* pEffect = 0;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t oidCreator = 0xFFFFFFFF;
    if (!pVM->StackPopEngineStructure(0, (void**)&pEffect)) {
        return -100;
    }
    if (pEffect) {
        oidCreator = pEffect->m_oidCreator;
    }
    delete pEffect;
    return pVM->StackPushObject(oidCreator) ? 0 : -99;
}
