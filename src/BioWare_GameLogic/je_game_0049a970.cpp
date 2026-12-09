// Function: je_game_0049a970
// Address:  0x0049a970 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:27:32.676Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049a970
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetAIParam (0x0049a970, 176 B, BioWare_GameLogic.cpp) is a __thiscall Aurora NWScript virtual machine command handler that pops a target object ID and an integer parameter from the VM stack and forwards the parameter to the creature's AI/animation controller at offset +0x1B8.
 * 
 * Parameters and layout:
 * - nCommandId (arg0), nNumParams (arg1): unused VM dispatch parameters (ret 0x8).
 * - Global g_pGameApp (0x0076c924) provides GetVirtualMachine() (m_pVM at +0x9C) and GetServer() (m_pServer at +0xA0).
 * - Local stack frame (0x0C bytes): uint32_t oidTarget (-0x0C, initialized to 0xFFFFFFFF), int nValue (-0x08, initialized to 0), and temporary CObjectID copy (-0x04) passed by const reference to CServerExoApp::GetGameObject (0x00461950).
 * - Callees: CVirtualMachine::StackPopObject (0x00694ca0), CVirtualMachine::StackPopInteger (0x006948f0), CServerExoApp::GetGameObject (0x00461950), CGameObject::AsCreature (vtable +0x24, slot 9), and CCreatureAI::SetAIValue (0x004fd590).
 * 
 * Algorithm and edge cases:
 * - Initializes nError = 0; pops oidTarget and nValue in order. If either pop fails, sets nError = -100 (0xffffff9c) and returns it.
 * - Resolves pObj via GetGameObject(CObjectID(oidTarget)) and guards pObj != NULL, pObj->AsCreature() != NULL, and pObj->AsCreature()->m_pAI != NULL before calling pCreature->m_pAI->SetAIValue(nValue).
 * 
 * Compiler codegen:
 * - Holding nError = 0 in edi across the if-branch allows MSVC 7.1 (/O2) to reuse edi for initializing nValue = 0, comparing pObj and m_pAI against zero, and returning 0; binding CCreature* pCreature = pObj->AsCreature() before calling SetAIValue ensures the third AsCreature() call runs before pushing nValue.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_id;
    CObjectID(uint32_t id) : m_id(id) {}
};

struct CCreatureAI {
    uint8_t m_pad00[0x10];
    int m_nParam10; // +0x10
    int m_nParam14; // +0x14

    void SetAIValue(int nValue);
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
    int ExecuteCommandSetAIParam(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandSetAIParam(int nCommandId, int nNumParams) {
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
            pCreature->m_pAI->SetAIValue(nValue);
        }
    } else {
        nError = -100;
    }

    return nError;
}
