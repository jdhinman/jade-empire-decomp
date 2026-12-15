// Function: je_game_00483260
// Address:  0x00483260 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:19:26.877Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483260
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetEffectDurationType(int nCommandId, int nParameters) is the NWScript GetEffectDurationType() virtual machine command handler in BioWare_GameLogic.cpp.
 * 
 * Parameters & Layout:
 * - this (ECX): CNWVirtualMachineCommands instance (unused in this handler).
 * - nCommandId ([esp+0x4]), nParameters ([esp+0x8]): Standard NWScript command handler arguments, cleaned via ret 0x8.
 * - Global g_pAppManager: Application manager singleton with CNWVirtualMachine* m_pVirtualMachine at +0x9C.
 * - CGameEffect (engine structure type 0): Offset +0x0A holds m_nSubType, whose low 3 bits (& 0x7) encode the effect duration type (instant, temporary, or permanent).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes a local CGameEffect* pEffect = 0 and loads pVM from g_pAppManager->m_pVirtualMachine.
 * 2. Pops engine structure type 0 (effect) from the VM stack via StackPopEngineStructure(0, (void**)&pEffect); returns -100 (0xFFFFFF9C, VM stack underflow/type error) on failure.
 * 3. Extracts pEffect->m_nSubType & 0x7 and pushes it via StackPushInteger; returns -99 (0xFFFFFF9D, VM stack overflow error) on failure.
 * 4. Deletes pEffect (invoking ~CGameEffect() and operator delete when non-null) and returns 0.
 * 
 * Edge Cases & Codegen:
 * If StackPushInteger fails, pEffect is not deleted before returning -99. Under MSVC 7.1 /O2 /Oy, initializing pEffect = 0 prior to loading pVM schedules mov DWORD PTR [esp+0x4], 0x0 ahead of the StackPopEngineStructure argument pushes, and delete pEffect lowers to a null check guarding ~CGameEffect() followed by operator delete.
 */

class CGameEffect {
public:
    unsigned char m_pad00[0x0A];
    unsigned char m_nSubType;

    ~CGameEffect();
};

class CNWVirtualMachine {
public:
    int StackPopEngineStructure(int nEngineStructureType, void** ppEngineStructure);
    int StackPushInteger(int nValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CNWVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetEffectDurationType(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetEffectDurationType(int nCommandId, int nParameters)
{
    CGameEffect* pEffect = 0;
    CNWVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;

    if (!pVM->StackPopEngineStructure(0, (void**)&pEffect)) {
        return -100;
    }

    int nDurationType = pEffect->m_nSubType & 0x7;
    if (!pVM->StackPushInteger(nDurationType)) {
        return -99;
    }

    delete pEffect;
    return 0;
}
