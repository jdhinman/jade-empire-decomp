// Function: je_game_00492170
// Address:  0x00492170 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:37:18.768Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00492170
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandEffectCreate (0x00492170, 183 B, BioWare_GameLogic.cpp) is a __thiscall Aurora NWScript VM command handler that pops a target object ID and an integer parameter, constructs a type-0x39 CGameEffect bound to that object, pushes it onto the VM stack as engine structure type 0, and destroys the temporary CGameEffect instance.
 * 
 * Parameters and layout:
 * - nCommandId (arg0), nNumParams (arg1): unused VM dispatch parameters (ret 0x8).
 * - Global g_pGameApp (0x0076c924) exposes GetVirtualMachine() (m_pVM at +0x9C) and GetServer() (m_pServer at +0xA0).
 * - Local stack frame (0x0C bytes): int nParam (-0x0C), uint32_t oidTarget (-0x08), and temporary CObjectID (-0x04).
 * - Callees: CVirtualMachine::StackPopObject (0x00694ca0), StackPopInteger (0x006948f0), CServerExoApp::CreateEffect (0x00424c30), CGameEffect::SetObjectParam (0x0050f9b0), CVirtualMachine::StackPushEngineStructure (0x00694c40), CGameEffect::~CGameEffect (0x0050f7d0), and operator delete (0x006b2306).
 * 
 * Algorithm and edge cases:
 * - Initializes nError = 0, oidTarget = 0xFFFFFFFF, nParam = 0, pEffect = NULL. If both pops succeed, allocates pEffect = CreateEffect(0x39, nParam) and sets object slot 0 to CObjectID(oidTarget); otherwise sets nError = -100 (0xffffff9c).
 * - Pushes pEffect as engine structure type 0 (setting nError = -99 / 0xffffff9d on push failure), deletes pEffect if non-null, and returns nError.
 * 
 * Compiler codegen:
 * - Declaring nError = 0 and nParam before oidTarget = 0xFFFFFFFF while deferring nParam = 0 reproduces MSVC 7.1's exact prologue store ordering and edi zero-reuse across all 57 instructions.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_id;
    CObjectID(uint32_t id) : m_id(id) {}
};

struct CGameEffect {
    ~CGameEffect();
    void SetObjectParam(int nIndex, const CObjectID& oidTarget);
};

struct CVirtualMachine {
    int StackPopObject(uint32_t* pOutObjectId);
    int StackPopInteger(int* pOutValue);
    int StackPushEngineStructure(int nStructType, void* pStruct);
};

struct CServerExoApp {
    CGameEffect* CreateEffect(int nEffectType, int nParam);
};

struct CGameApp {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVM;   // +0x9C
    CServerExoApp* m_pServer; // +0xA0

    CVirtualMachine* GetVirtualMachine() { return m_pVM; }
    CServerExoApp* GetServer() { return m_pServer; }
};

extern CGameApp* g_pGameApp;

struct CNWVirtualMachineCommands {
    int ExecuteCommandEffectCreate(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandEffectCreate(int nCommandId, int nNumParams) {
    (void)nCommandId;
    (void)nNumParams;

    int nError = 0;
    int nParam;
    uint32_t oidTarget = 0xFFFFFFFF;
    nParam = 0;
    CGameEffect* pEffect = 0;

    if (g_pGameApp->GetVirtualMachine()->StackPopObject(&oidTarget) &&
        g_pGameApp->GetVirtualMachine()->StackPopInteger(&nParam)) {
        pEffect = g_pGameApp->GetServer()->CreateEffect(0x39, nParam);
        pEffect->SetObjectParam(0, CObjectID(oidTarget));
    } else {
        nError = -100;
    }

    if (!g_pGameApp->GetVirtualMachine()->StackPushEngineStructure(0, pEffect)) {
        nError = -99;
    }

    if (pEffect != 0) {
        delete pEffect;
    }

    return nError;
}
