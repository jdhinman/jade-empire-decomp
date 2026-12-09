// Function: je_game_004931a0
// Address:  0x004931a0 (184 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:09:56.303Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004931a0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandCreatureAction (0x004931a0, 184 B, BioWare_GameLogic.cpp) is a __thiscall Aurora NWScript VM command handler that pops a target object ID, a 16-bit action/state identifier, and an optional third boolean flag (defaulting to 1 when nNumParams <= 2), then dispatches to the creature's virtual method at vtable +0x128.
 * 
 * Parameters and layout:
 * - nCommandId (arg0, unused), nNumParams (arg1): VM parameter count tested via nNumParams > 2 (ret 0x8).
 * - Global g_pGameApp (0x0076c924) exposes GetVirtualMachine() (m_pVM at +0x9C) and GetServer() (m_pServer at +0xA0).
 * - Local stack frame (0x0C bytes): int bFlag (-0x0C, default 1), int nActionId (-0x08, default 0), uint32_t oidTarget (-0x04); dead parameter slot nNumParams is reused as the temporary CObjectID for GetGameObject.
 * - Callees: CVirtualMachine::StackPopObject (0x00694ca0), StackPopInteger (0x006948f0), CServerExoApp::GetGameObject (0x00461950), CGameObject::AsCreature (vtable +0x18, slot 6), and CCreature::ApplyCreatureAction (vtable +0x128, slot 74).
 * 
 * Algorithm and edge cases:
 * - Pops oidTarget, nActionId, and (when nNumParams > 2) bFlag; any failed pop returns -100 (0xffffff9c).
 * - Resolves pObj via GetGameObject(CObjectID(oidTarget)) and, if pObj != NULL && pObj->AsCreature() != NULL, calls ApplyCreatureAction((uint16_t)nActionId, 0, bFlag). Returns 0.
 * 
 * Compiler codegen:
 * - Splitting the three pop guards into separate if statements keeps the shared return -100 epilogue inline immediately after the third pop, while passing (uint16_t)nActionId to an int parameter emits movzx ecx, WORD PTR [esp+0xc] across all 60 instructions.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_id;
    CObjectID(uint32_t id) : m_id(id) {}
};

struct CCreature {
    virtual void V0();  virtual void V1();  virtual void V2();  virtual void V3();
    virtual void V4();  virtual void V5();  virtual void V6();  virtual void V7();
    virtual void V8();  virtual void V9();  virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V70(); virtual void V71();
    virtual void V72(); virtual void V73();
    virtual void ApplyCreatureAction(int nActionId, int nSubParam, int bFlag); // +0x128
};

struct CGameObject {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual CCreature* AsCreature(); // +0x18
};

struct CVirtualMachine {
    int StackPopObject(uint32_t* pOutOid);
    int StackPopInteger(int* pOutVal);
};

struct CServerExoApp {
    CGameObject* GetGameObject(const CObjectID& id);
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
    int ExecuteCommandCreatureAction(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandCreatureAction(int nCommandId, int nNumParams) {
    (void)nCommandId;

    CVirtualMachine* pVM = g_pGameApp->GetVirtualMachine();
    int bFlag;
    int nActionId = 0;
    bFlag = 1;
    uint32_t oidTarget;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nActionId)) {
        return -100;
    }
    if (nNumParams > 2) {
        if (!pVM->StackPopInteger(&bFlag)) {
            return -100;
        }
    }

    CGameObject* pObj = g_pGameApp->GetServer()->GetGameObject(CObjectID(oidTarget));
    if (pObj != 0 && pObj->AsCreature() != 0) {
        pObj->AsCreature()->ApplyCreatureAction((uint16_t)nActionId, 0, bFlag);
    }

    return 0;
}
