// Function: je_game_00480290
// Address:  0x00480290 (167 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:54:33.130Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00480290
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora Engine NWScript virtual machine command handler in CNWVirtualMachineCommands (BioWare_GameLogic.cpp). Implements a script effect constructor command that pops one integer parameter from the NWScript VM stack, creates a CGameEffect instance of type 0x23 (35) via the global effect factory, configures its creator object ID and integer slot 0, pushes the effect as engine structure type 0 (ENGINE_STRUCTURE_EFFECT) onto the VM stack, and destroys the temporary heap object.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CNWVirtualMachineCommands* with m_oidObjectRunScript at offset +0x08 (uint32_t object ID of the currently executing script owner).
 * - nCommandId, nParameters: Unused standard __thiscall VM command dispatch arguments (8 bytes cleaned via ret 0x8).
 * - g_pAppManager (global pointer): CAppManager* containing m_pVirtualMachine at +0x9C and m_pEffectFactory at +0xA0.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes local nValue = 0 and calls StackPopInteger(&nValue) on the active CVirtualMachine. Returns -100 (NWScript VM stack underflow error) immediately on failure.
 * 2. Allocates a CGameEffect via CreateEffect(0x23, 0), copies m_oidObjectRunScript to a local object ID, passes it to SetCreator, and stores nValue into integer slot 0 via SetInteger(0, nValue).
 * 3. Pushes the effect onto the VM stack via StackPushEngineStructure(0, pEffect), which deep-copies the engine structure; if pushing fails, sets nResult to -99 (VM stack overflow error).
 * 4. Invokes delete pEffect (null-checked destructor call + operator delete) and returns nResult (0 on success).
 * 
 * Compiler Codegen Notes:
 * Inline accessor helpers (GetAppManager, GetVirtualMachine, GetEffectFactory) reproduce the exact MSVC 7.1 scratch register round-robin allocation (EAX/EDX/ECX) and store-before-push ordering around SetCreator with zero stack delta.
 */

#include "je_common.h"

class CGameEffect {
public:
    ~CGameEffect();
    void SetCreator(const uint32_t& oidCreator);
    void SetInteger(int nIndex, int nValue);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
    int StackPushEngineStructure(int nStructureId, void* pStructure);
};

class CEffectFactory {
public:
    CGameEffect* CreateEffect(int nEffectType, int nSubType);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CEffectFactory* m_pEffectFactory;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CEffectFactory* GetEffectFactory() { return m_pEffectFactory; }
};

extern CAppManager* g_pAppManager;

inline CAppManager* GetAppManager() {
    return g_pAppManager;
}

class CNWVirtualMachineCommands {
public:
    unsigned char m_pad00[0x8];
    uint32_t m_oidObjectRunScript;

    int ExecuteCommandEffectByInteger(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandEffectByInteger(int nCommandId, int nParameters) {
    int nValue = 0;
    if (!GetAppManager()->GetVirtualMachine()->StackPopInteger(&nValue)) {
        return -100;
    }

    CGameEffect* pEffect = GetAppManager()->GetEffectFactory()->CreateEffect(0x23, 0);
    uint32_t oidCreator = m_oidObjectRunScript;
    pEffect->SetCreator(oidCreator);
    pEffect->SetInteger(0, nValue);

    int nResult = 0;
    if (!GetAppManager()->GetVirtualMachine()->StackPushEngineStructure(0, pEffect)) {
        nResult = -99;
    }

    delete pEffect;
    return nResult;
}
