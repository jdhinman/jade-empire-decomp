// Function: je_game_0047fdd0
// Address:  0x0047fdd0 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:10:15.610Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047fdd0
/*
 * Notes:
 * Purpose: BioWare Aurora/Odyssey NWScript virtual machine command handler in BioWare_GameLogic.cpp (VA 0x0047fdd0, 130 bytes) that constructs a game effect of type 9 from a single integer script parameter, sets effect flag bits 0x18 (bits 3 and 4) on the effect header, stores the popped integer at parameter index 0, pushes the effect onto the script VM stack as engine structure type 0, and destroys/frees the temporary effect instance.
 * Struct layout: g_pAppManager holds CScriptVM* at offset 0x9C and CEffectFactory* at offset 0xA0. CGameEffect stores its 1-byte bitflags field (m_nFlags) at offset 0x0A.
 * Calling convention: 32-bit x86 __thiscall member function of CNWVirtualMachineCommands taking (int32_t nCommandId, int32_t nParameters) on the stack (callee cleans via `ret 0x8`), returning 0 on success, -100 (0xFFFFFF9C) on StackPopInteger failure, or -99 (0xFFFFFF9D) on StackPushEngineStructure failure.
 * VC7.1 codegen: Under MSVC .NET 2003 (/O2 /Oy), `xor ebx, ebx` serves both to zero-initialize `nValue`, supply constant 0 arguments to CreateEffect/SetInteger/StackPushEngineStructure, and initialize `nResult = 0` (overwritten with 0xFFFFFF9D on push failure). The global g_pAppManager pointer is reloaded after StackPopInteger due to call aliasing, and the non-virtual Destroy() + __cdecl FreeMemory() sequence avoids any null check or EH frame.
 */

#include "je_common.h"

struct CGameEffect {
    uint8_t pad00[0x0a];
    uint8_t m_nFlags;

    void SetInteger(int32_t nIndex, int32_t nValue);
    void Destroy();
};

struct CScriptVM {
    int32_t StackPopInteger(int32_t* pOutValue);
    int32_t StackPushEngineStructure(int32_t nStructureType, void* pStructure);
};

struct CEffectFactory {
    CGameEffect* CreateEffect(int32_t nEffectType, int32_t nCreatorId);
};

struct CGameAppManager {
    uint8_t pad00[0x9c];
    CScriptVM* m_pScriptVM;
    CEffectFactory* m_pEffectFactory;
};

extern CGameAppManager* g_pAppManager;
extern "C" void FreeMemory(void* pPtr);

class CNWVirtualMachineCommands {
public:
    int32_t sub_0047fdd0(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::sub_0047fdd0(int32_t nCommandId, int32_t nParameters) {
    int32_t nValue = 0;
    CScriptVM* pVM = g_pAppManager->m_pScriptVM;
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }

    CGameEffect* pEffect = g_pAppManager->m_pEffectFactory->CreateEffect(9, 0);
    pEffect->m_nFlags |= 0x18;
    pEffect->SetInteger(0, nValue);

    int32_t nResult = 0;
    if (!pVM->StackPushEngineStructure(0, pEffect)) {
        nResult = -99;
    }

    pEffect->Destroy();
    FreeMemory(pEffect);
    return nResult;
}
