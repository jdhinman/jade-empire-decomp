// Function: je_game_0049b270
// Address:  0x0049b270 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:29:17.352Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049b270
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetCreatureAIBehaviorFlag (0x0049b270, 176 B, BioWare_GameLogic.cpp) is a __thiscall Aurora NWScript virtual machine command handler that pops a target object ID and an integer flag from the VM stack and forwards it to CCreatureAI::SetAIBehaviorFlag (0x004fd800) on the creature's AI/animation controller at offset +0x1B8.
 * 
 * Parameters and layout:
 * - nCommandId (arg0), nNumParams (arg1): unused VM dispatch parameters (ret 0x8).
 * - Global g_pGameApp (0x0076c924) provides GetVirtualMachine() (m_pVM at +0x9C) and GetServer() (m_pServer at +0xA0).
 * - Local stack frame (0x0C bytes): uint32_t oidTarget (-0x0C, 0xFFFFFFFF), int nValue (-0x08, 0), and temporary CObjectID (-0x04) passed by const reference to CServerExoApp::GetGameObject (0x00461950).
 * - Callees: CVirtualMachine::StackPopObject (0x00694ca0), CVirtualMachine::StackPopInteger (0x006948f0), CServerExoApp::GetGameObject (0x00461950), CGameObject::AsCreature (vtable +0x24, slot 9), and CCreatureAI::SetAIBehaviorFlag (0x004fd800).
 * 
 * Algorithm and edge cases:
 * - Initializes nError = 0; pops oidTarget and nValue. If either pop fails, sets nError = -100 (0xffffff9c).
 * - Resolves pObj via GetGameObject(CObjectID(oidTarget)) and guards pObj != NULL, pObj->AsCreature() != NULL, and pObj->AsCreature()->m_pAI != NULL before calling pCreature->m_pAI->SetAIBehaviorFlag(nValue).
 * 
 * Compiler codegen:
 * - Holding nError = 0 in edi via if/else reproduces edi zero-reuse across the whole body, and binding CCreature* pCreature = pObj->AsCreature() ensures AsCreature() executes before pushing nValue (exact sister of 0x0049a970).
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_id;
    CObjectID(uint32_t id) : m_id(id) {}
};

struct CCreatureAI {
    void SetAIBehaviorFlag(int nFlag);
};

struct CCreature {
    uint8_t m_pad00[0x1B8];
    CCreatureAI* m_pAI; // +0x1B8
};

struct CGameObject {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual CCreature* AsCreature(); // +0x24
};

struct CVirtualMachine {
    int StackPopObject(uint32_t* pOutObjectId);
    int StackPopInteger(int* pOutValue);
};

struct CServerExoApp {
    CGameObject* GetGameObject(const CObjectID& id);
};

struct CGameApp {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVM;    // +0x9C
    CServerExoApp* m_pServer;  // +0xA0

    CVirtualMachine* GetVirtualMachine() { return m_pVM; }
    CServerExoApp* GetServer() { return m_pServer; }
};

extern CGameApp* g_pGameApp;

struct CNWVirtualMachineCommands {
    int ExecuteCommandSetCreatureAIBehaviorFlag(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandSetCreatureAIBehaviorFlag(int nCommandId, int nNumParams) {
    (void)nCommandId;
    (void)nNumParams;

    uint32_t oidTarget = 0xFFFFFFFF;
    int nValue = 0;
    int nError = 0;

    if (g_pGameApp->GetVirtualMachine()->StackPopObject(&oidTarget) &&
        g_pGameApp->GetVirtualMachine()->StackPopInteger(&nValue)) {
        CGameObject* pObj = g_pGameApp->GetServer()->GetGameObject(CObjectID(oidTarget));
        if (pObj != 0 && pObj->AsCreature() != 0 && pObj->AsCreature()->m_pAI != 0) {
            CCreature* pCreature = pObj->AsCreature();
            pCreature->m_pAI->SetAIBehaviorFlag(nValue);
        }
    } else {
        nError = -100;
    }

    return nError;
}
