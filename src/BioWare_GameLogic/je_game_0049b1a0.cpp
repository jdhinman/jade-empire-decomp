// Function: je_game_0049b1a0
// Address:  0x0049b1a0 (207 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:34:05.359Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049b1a0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetCreatureAITarget (0x0049b1a0, 207 bytes) is an NWScript virtual machine command handler in BioWare's Aurora Engine that retrieves an indexed combat/AI target object ID from a creature's AI controller (+0x1b8) and pushes the resulting object ID onto the script stack.
 * 
 * Parameters & Key Offsets:
 * - Standard VM command signature (int nCommandId, int nNumParams), unused because operands come from the script stack.
 * - Reads g_pGameApp->m_pVM (+0x9c) to pop oidTarget (StackPopObject, 0x00694ca0) and nIndex (StackPopInteger, 0x006948f0), pushing oidResult via StackPushObject (0x00694cf0).
 * - Resolves oidTarget via g_pGameApp->m_pServer (+0xa0)->GetGameObject(const CObjectID&) (0x00461950), downcasts via CGameObject::AsCreature() (vtable slot 9, +0x24), and reads CCreature::m_pAI (+0x1b8).
 * - Invokes CCreatureAI::GetCombatTargetByIndex(int) (0x004fba30), returning CObjectID by value via hidden sret pointer.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes oidTarget = 0xFFFFFFFF, nIndex = 0, oidResult = 0xFFFFFFFF, nError = 0.
 * 2. Pops oidTarget and nIndex; on pop failure sets nError = -100.
 * 3. On pop success, resolves pObj; if pObj, pObj->AsCreature(), and m_pAI are non-null, reads `pAI->GetCombatTargetByIndex(nIndex).m_id` into oidResult.
 * 4. Unconditionally pushes oidResult onto the VM stack, setting nError = -99 if the push fails, and returns nError.
 * 
 * Codegen Notes:
 * Staging `CCreatureAI* pAI = pObj->AsCreature()->m_pAI;` before invoking `GetCombatTargetByIndex(nIndex)` makes MSVC 7.1 load `m_pAI` into `eax` while loading `nIndex` into `ecx`, then transfer `mov ecx, eax` right before the call, matching all 68 instructions identically.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_id;
    CObjectID(uint32_t id) : m_id(id) {}
};

struct CCreatureAI {
    CObjectID GetCombatTargetByIndex(int nIndex);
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
    int StackPushObject(uint32_t oidValue);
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
    int ExecuteCommandGetCreatureAITarget(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandGetCreatureAITarget(int nCommandId, int nNumParams) {
    (void)nCommandId;
    (void)nNumParams;

    uint32_t oidTarget = 0xFFFFFFFF;
    int nIndex = 0;
    uint32_t oidResult = 0xFFFFFFFF;
    int nError = 0;

    if (g_pGameApp->GetVirtualMachine()->StackPopObject(&oidTarget) &&
        g_pGameApp->GetVirtualMachine()->StackPopInteger(&nIndex)) {
        CGameObject* pObj = g_pGameApp->GetServer()->GetGameObject(CObjectID(oidTarget));
        if (pObj != 0 && pObj->AsCreature() != 0 && pObj->AsCreature()->m_pAI != 0) {
            CCreatureAI* pAI = pObj->AsCreature()->m_pAI;
            oidResult = pAI->GetCombatTargetByIndex(nIndex).m_id;
        }
    } else {
        nError = -100;
    }

    if (!g_pGameApp->GetVirtualMachine()->StackPushObject(oidResult)) {
        nError = -99;
    }

    return nError;
}
