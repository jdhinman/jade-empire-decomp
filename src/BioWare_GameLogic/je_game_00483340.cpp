// Function: je_game_00483340
// Address:  0x00483340 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:19:41.534Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483340
/*
 * Notes:
 * CSWVirtualMachineCommands::ExecuteCommandGetEffectSubType(int nCommandId, int nParameters) is the NWScript virtual machine command handler implementing GetEffectSubType(effect eEffect) in the BioWare Aurora/Odyssey engine game logic subsystem.
 * 
 * Using the __thiscall convention (two unused 32-bit stack parameters, ret 0x8), the handler initializes a local CGameEffect* pEffect to NULL on a 4-byte stack slot (allocated via push ecx) and caches g_pAppManager->m_pVirtualMachine (+0x9c) in ESI. It pops engine structure type 0 (ENGINE_STRUCTURE_EFFECT) via CVirtualMachine::StackPopEngineStructure(0, (void**)&pEffect), returning -100 (0xffffff9c, VM_ERROR_STACK_UNDERFLOW) if the pop fails.
 * 
 * On success, it reads the subtype bitfield m_nSubType at CGameEffect +0x0a, masks it with 0x18 (the Aurora effect subtype mask covering SUBTYPE_MAGICAL = 0x08, SUBTYPE_EXTRAORDINARY = 0x10, and SUBTYPE_SUPERNATURAL = 0x18), and pushes the masked integer onto the VM stack via CVirtualMachine::StackPushInteger(int). If the push fails, it returns -99 (0xffffff9d, VM_ERROR_STACK_OVERFLOW). Otherwise it frees the popped temporary effect via delete pEffect (null-checked non-virtual ~CGameEffect() followed by operator delete) and returns 0 (VM_ERROR_NONE). Under MSVC 7.1 /O2 /Oy, masking the 16-bit m_nSubType with 0x18 narrows to a single-byte load (mov al, [edx+0xa]; and eax, 0x18).
 */

#include "je_common.h"

class CGameEffect {
public:
    ~CGameEffect();

    uint8_t m_pad00[0x0a];
    uint16_t m_nSubType;  // 0x0a
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int nEngineType, void** ppOut);
    int StackPushInteger(int nValue);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CSWVirtualMachineCommands {
public:
    int ExecuteCommandGetEffectSubType(int nCommandId, int nParameters);
};

int CSWVirtualMachineCommands::ExecuteCommandGetEffectSubType(int nCommandId, int nParameters)
{
    CGameEffect* pEffect = 0;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;

    if (!pVM->StackPopEngineStructure(0, (void**)&pEffect)) {
        return -100;
    }

    if (!pVM->StackPushInteger(pEffect->m_nSubType & 0x18)) {
        return -99;
    }

    delete pEffect;
    return 0;
}
