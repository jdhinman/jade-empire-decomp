// Function: je_game_004833b0
// Address:  0x004833b0 (110 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:42:41.100Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004833b0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetEffectType implements a NWScript virtual machine command handler that pops a CGameEffect engine structure from the VM stack, pushes its 16-bit effect type ID as an integer, and destroys the popped effect clone.
 * 
 * Parameters: int nCommandId and int nNumParams (standard 8-byte __thiscall script command signature returning with ret 8).
 * 
 * Key globals and fields: g_pAppManager->m_pVirtualMachine (+0x9C) provides StackPopEngineStructure(0, void**) and StackPushInteger(int). CGameEffect stores m_nEffectType (unsigned short) at +0x8 and defines a non-virtual destructor.
 * 
 * Algorithm: Initializes CGameEffect* pEffect = 0 on the stack and calls StackPopEngineStructure(0, &pEffect); returns -100 (0xFFFFFF9C) on failure. Zero-extends pEffect->m_nEffectType and pushes it via StackPushInteger; returns -99 (0xFFFFFF9D) on overflow. Otherwise invokes delete pEffect (destructor followed by operator delete) and returns 0.
 * 
 * Compiler codegen details: MSVC 7.1 reserves a 4-byte stack slot via push ecx, checks pEffect != 0 before invoking ~CGameEffect() and operator delete, and emits inline epilogues for both error returns.
 */

class CGameEffect {
public:
    int m_nPad0[2];
    unsigned short m_nEffectType;
    unsigned short m_nPad1;

    ~CGameEffect();
};

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
    int StackPopEngineStructure(int nStructType, void** ppOutStruct);
};

class CAppManager {
public:
    int m_nPad0[39];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetEffectType(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandGetEffectType(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CGameEffect* pEffect = 0;
    if (!pVM->StackPopEngineStructure(0, (void**)&pEffect)) {
        return -100;
    }
    if (!pVM->StackPushInteger(pEffect->m_nEffectType)) {
        return -99;
    }
    delete pEffect;
    return 0;
}
