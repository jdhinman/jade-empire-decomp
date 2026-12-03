// Function: je_game_00480530
// Address:  0x00480530 (198 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:33:15.467Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00480530
/*
 * Notes:
 * Implements an NWScript virtual machine effect-constructor command handler in CNWVirtualMachineCommands. It retrieves the global VM pointer from g_pGameApp+0x9c and pops one integer parameter via CVirtualMachine::StackPopInteger, returning -100 (0xffffff9c, stack underflow) if the pop fails. Otherwise, it constructs a 0x34-byte CGameEffect on the stack (guarded by SEH state 0), sets its 16-bit effect type field at offset +0x00 to 0x0b, and stores the popped integer into effect integer slot 0 via CGameEffect::SetInteger(0, nVal). It then pushes the effect onto the VM stack as engine structure type 1 via StackPushEngineStructure(1, &effect). If pushing fails, it destroys the local effect and returns -99 (0xffffff9d, stack overflow); otherwise it destroys the local effect and returns 0. Modders can inspect or hook this handler to customize scripted effect type 0x0b creation.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

class CGameEffect {
public:
    CGameEffect();
    ~CGameEffect();
    void SetInteger(int32_t nIndex, int32_t nValue);

    uint16_t m_nType;
    uint16_t m_pad02;
    uint32_t m_pad04[12];
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pVal);
    int32_t StackPushEngineStructure(int32_t nType, void* pStruct);
};

struct CGameApp {
    uint32_t m_pad00[39];
    CVirtualMachine* m_pVM;
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandEffectDeath(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandEffectDeath(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    int32_t nVal;
    if (!pVM->StackPopInteger(&nVal)) {
        return -100;
    }
    CGameEffect effect;
    effect.m_nType = 0xb;
    effect.SetInteger(0, nVal);
    if (!pVM->StackPushEngineStructure(1, &effect)) {
        return -99;
    }
    return 0;
}
