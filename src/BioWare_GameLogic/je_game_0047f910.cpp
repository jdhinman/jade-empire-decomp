// Function: je_game_0047f910
// Address:  0x0047f910 (300 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:47:30.851Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047f910
/*
 * Notes:
 * NWScript VM effect-constructor command handler (`CNWVirtualMachineCommands::ExecuteCommandCreateEffect`, `__thiscall`, `ret 0x8`) that pops two integer arguments, allocates and initializes a `CGameEffect`, attaches the current script object as creator if valid, pushes the effect onto the VM stack, and frees the temporary heap instance.
 * 
 * Parameters & Key Offsets:
 * - `g_pAppManager->m_pVirtualMachine` (`+0x9c`): pops `nParam1` and `nParam2` via two separate `StackPopInteger` checks, returning `-100` (`0xffffff9c`) inline if either fails.
 * - `CGameEffect` (`0x100` bytes): allocated via `new CGameEffect(1)` under MSVC 7.1 `/EHsc` state `0`; sets `m_nType` (`+0x08`) to `g_nEffectType` (`8`), sets flags `m_nFlags |= 0x18` (`+0x0a`), and writes integer slots `0` and `1` via `SetInteger`.
 * - `this->m_oidObjectSelf` (`+0x08`): looked up via `g_pAppManager->GetServerExoApp()->GetGameObject(GetObjectSelf())` (`+0xa0`); if non-null, calls `pEffect->SetCreator(GetObjectSelf())`.
 * 
 * Algorithm & Codegen:
 * - Pushes the effect via `pVM->StackPushEngineStructure(0, pEffect)`, recording `-99` (`0xffffff9d`) on push failure and `0` otherwise, then destroys `pEffect` (`~CGameEffect()` + `operator delete`) unconditionally before returning.
 * - Splitting the two `StackPopInteger` early returns keeps `return -100` inline, and calling `GetServerExoApp()` reproduces the exact `ecx`/`edx` scratch register assignment at `GetGameObject`.
 */

#include "je_common.h"

extern uint16_t g_nEffectType;

struct CGameEffect {
    uint8_t m_pad00[0x08];
    uint16_t m_nType;
    uint8_t m_nFlags;
    uint8_t m_pad0B[0xf5];

    CGameEffect(int32_t bGenerateId);
    ~CGameEffect();

    void SetInteger(int32_t nIndex, int32_t nValue);
    void SetCreator(const uint32_t& oidCreator);
};

struct CVirtualMachine {
    int32_t StackPopInteger(int32_t* pValue);
    int32_t StackPushEngineStructure(int32_t nStructType, void* pStruct);
};

struct CGameObject;

struct CServerExoApp {
    CGameObject* GetGameObject(const uint32_t& oidObject);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;

    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

struct CNWVirtualMachineCommands {
    uint8_t m_pad00[0x08];
    uint32_t m_oidObjectSelf;

    uint32_t GetObjectSelf() { return m_oidObjectSelf; }
    int32_t ExecuteCommandCreateEffect(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandCreateEffect(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int32_t nParam1;
    int32_t nParam2;
    if (!pVM->StackPopInteger(&nParam1)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nParam2)) {
        return -100;
    }

    CGameEffect* pEffect = new CGameEffect(1);
    pEffect->m_nType = g_nEffectType;
    pEffect->m_nFlags |= 0x18;
    pEffect->SetInteger(0, nParam1);
    pEffect->SetInteger(1, nParam2);

    if (g_pAppManager->GetServerExoApp()->GetGameObject(GetObjectSelf())) {
        pEffect->SetCreator(GetObjectSelf());
    }

    int32_t nResult = 0;
    if (!pVM->StackPushEngineStructure(0, pEffect)) {
        nResult = -99;
    }

    delete pEffect;
    return nResult;
}
