// Function: je_game_0047fa40
// Address:  0x0047fa40 (300 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:48:44.384Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047fa40
/*
 * Notes:
 * Subsystem & Role: NWScript virtual machine effect-constructor command handler (CNWVirtualMachineCommands::ExecuteCommandEffect) creating a type-7 CGameEffect configured with two integer parameters and pushing it onto the VM stack as engine structure type 0.
 * 
 * Parameters & Layout: __thiscall taking two unused standard VM handler stack args (nCommandId, nParameters; ret 0x8). CNWVirtualMachineCommands stores the executing script object ID m_oidObjectRunScript at +0x08. CAppManager holds CVirtualMachine* at +0x9C and CServerExoApp* at +0xA0. CGameEffect is 0x100 bytes with uint16_t m_nType at +0x08 and uint8_t m_nSubType at +0x0A.
 * 
 * Algorithm & Side Effects:
 * Pops two integers (nParam1, nParam2) via CVirtualMachine::StackPopInteger, returning -100 (VM stack underflow) if either fails. Heap-allocates a 0x100-byte CGameEffect(1), ORs m_nSubType with 0x18, sets m_nType from static uint16_t g_nEffectType (7), and calls SetInteger(0, nParam1) and SetInteger(1, nParam2). If CServerExoApp::GetGameObject finds the script's current object, attaches it via SetCreator. Pushes the effect via StackPushEngineStructure(0, pEffect) (setting error -99 on overflow), deletes pEffect, and returns the status code.
 * 
 * Codegen: MSVC 7.1 (/O2 /EHsc) keeps separate early-return checks inline at L23, uses EH state 0 around `new CGameEffect(1)` in a 0x10-byte local frame, and loads `g_nEffectType` via `mov ax, ds:<addr>` without constant folding.
 */

#include "je_common.h"

static uint16_t g_nEffectType = 7;

class CGameEffect {
public:
    CGameEffect(int32_t bCreateId);
    ~CGameEffect();

    void SetInteger(int32_t nIndex, int32_t nValue);
    void SetCreator(const uint32_t& oidCreator);

    uint8_t m_pad00[0x8];
    uint16_t m_nType;
    uint8_t m_nSubType;
    uint8_t m_pad0b[0xf5];
};

class CGameObject;

class CServerExoApp {
public:
    CGameObject* GetGameObject(const uint32_t& oidObject);
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pnOut);
    int32_t StackPushEngineStructure(int32_t nStructType, void* pStruct);
};

struct CAppManager {
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandEffect(int32_t nCommandId, int32_t nParameters);

    uint32_t GetCurrentObjectId() const { return m_oidObjectRunScript; }

    uint8_t m_pad00[0x8];
    uint32_t m_oidObjectRunScript;
};

int32_t CNWVirtualMachineCommands::ExecuteCommandEffect(int32_t nCommandId, int32_t nParameters) {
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
    pEffect->m_nSubType |= 0x18;
    pEffect->m_nType = g_nEffectType;
    pEffect->SetInteger(0, nParam1);
    pEffect->SetInteger(1, nParam2);

    if (g_pAppManager->GetServerExoApp()->GetGameObject(GetCurrentObjectId())) {
        pEffect->SetCreator(GetCurrentObjectId());
    }

    int32_t nResult = 0;
    if (!pVM->StackPushEngineStructure(0, pEffect)) {
        nResult = -99;
    }
    delete pEffect;
    return nResult;
}
