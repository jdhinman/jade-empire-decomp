// Function: je_game_004920e0
// Address:  0x004920e0 (138 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:57:28.311Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004920e0
/*
 * Notes:
 * Purpose: NWScript/BioWare VM command handler in BioWare_GameLogic.cpp (sub_004920e0, 138 bytes). It pops a single 32-bit integer parameter from the scripting virtual machine stack (je_crt_006948f0), creates a temporary CGameEffect of type 0x20 via the effect factory (je_ai_00424c30), sets subtype/flag bits 0x18 (bits 3 and 4) and sets the 32-bit field at +0xec to 1, pushes the effect as engine structure type 0 (effect) onto the VM stack (je_crt_00694c40), and then destroys the temporary heap-allocated CGameEffect via non-virtual destructor (je_game_0050f7d0) and operator delete (je_crt_006b2306).
 * 
 * Struct offsets: CAppManager +0x9c is CVirtualMachine* m_pVirtualMachine and +0xa0 is CEffectFactory* m_pEffectFactory. CGameEffect +0x0a is uint8_t m_nSubType (OR'd with 0x18 via byte-wide OR) and +0xec is int32_t m_nExpose (set to 1).
 * 
 * ABI and codegen rationale: Uses __stdcall (ret 0x8) with two 32-bit stack parameters (command ID and parameter count, both unused in the body). Inline GetAppManager(), GetVirtualMachine(), and GetEffectFactory() accessors match BioWare's engine idiom and steer MSVC .NET 2003 (/O2 /Ob2 /Oy) to keep the global pointer load in EAX (mov eax, ds:<addr>) rather than reloading directly into ECX, preserving EDX for the stack parameter address. Standard C++ delete on a pointer to a class with a non-virtual destructor emits the null guard, direct destructor call, and cdecl operator delete call without EH frames under /EHsc.
 * 
 * Edge cases and error codes: Returns 0 on success. If popping the integer argument fails, no effect is created (pEffect remains NULL) and the return code is set to -100 (0xffffff9c, VM stack underflow), yet the function still attempts to push NULL as engine structure 0 onto the VM stack. If pushing the engine structure fails, the return code is overwritten with -99 (0xffffff9d, VM stack overflow). Cleanup safely checks for NULL before invoking the destructor and freeing memory.
 */

#include "je_common.h"

struct CGameEffect {
    uint8_t m_pad00[0x0a];
    uint8_t m_nSubType;
    uint8_t m_pad0b[0xe1];
    int32_t m_nExpose;
    ~CGameEffect();
};

struct CVirtualMachine {
    int32_t StackPopInteger(int32_t* pValue);
    int32_t StackPushEngineStructure(int32_t nStructType, void* pStruct);
};

struct CEffectFactory {
    CGameEffect* CreateEffect(int32_t nType, int32_t nParam);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CEffectFactory* m_pEffectFactory;
    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CEffectFactory* GetEffectFactory() { return m_pEffectFactory; }
};

extern CAppManager* g_pAppManager;
inline CAppManager* GetAppManager() { return g_pAppManager; }

int32_t __stdcall sub_004920e0(int32_t nCommandId, int32_t nParameters) {
    int32_t nResult = 0;
    int32_t nParam = 0;
    CGameEffect* pEffect = 0;
    if (GetAppManager()->GetVirtualMachine()->StackPopInteger(&nParam)) {
        pEffect = GetAppManager()->GetEffectFactory()->CreateEffect(0x20, nParam);
        pEffect->m_nSubType |= 0x18;
        pEffect->m_nExpose = 1;
    } else {
        nResult = -100;
    }
    if (!GetAppManager()->GetVirtualMachine()->StackPushEngineStructure(0, pEffect)) {
        nResult = -99;
    }
    delete pEffect;
    return nResult;
}
