// Function: je_crt_0049eaf0
// Address:  0x0049eaf0 (168 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:48:43.865Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049eaf0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandNotifyPartyTarget (0x0049eaf0, 168 bytes, __thiscall, 2 stack args, ret 0x8) implements a NWScript virtual machine command that pops a target object ID, resolves its containing module, and notifies the animation state of every non-NULL party member with that target object ID.
 * 
 * Parameters & object layout:
 * - nCommandId, nParameters: standard Aurora VM command signature (unused).
 * - CGameApp: CVirtualMachine* m_pVirtualMachine (+0x9C, via GetVirtualMachine()), CGameServer* m_pServer (+0xA0, via GetServer()).
 * - CModule: CPartyTable* m_pPartyTable at +0x550.
 * - CPartyTable: int m_nNumMembers (+0x00), CPartyMember* GetMember(int nIndex, int bFlag) (0x004fc6b0).
 * - CPartyMember: CAnimState* m_pAnimState (+0x1B8), with NotifyTarget(const CObjectID&) (0x004fd6e0).
 * 
 * Algorithm & side effects:
 * 1. Initializes oidTarget = 0xFFFFFFFF and nError = 0, then pops oidTarget via GetVirtualMachine()->StackPopObject(&oidTarget).
 * 2. On stack pop failure, sets nError = -100 (0xFFFFFF9C, VM stack underflow).
 * 3. On success, looks up pModule = GetServer()->GetModuleByObject(CObjectID(oidTarget)) (0x004611b0). If non-NULL, loops i from 0 while i < pModule->m_pPartyTable->m_nNumMembers, fetching GetMember(i, 0) and invoking pMember->m_pAnimState->NotifyTarget(CObjectID(oidTarget)) whenever pMember != NULL.
 * 4. Returns nError.
 * 
 * Compiler codegen:
 * - Constructing two temporary CObjectID(oidTarget) values alongside `uint32_t oidTarget` produces the exact 0xC-byte stack frame.
 * - Assigning `nError = -100` in the else branch with a single `return nError` causes MSVC 7.1 to keep `xor ebx, ebx` / `mov eax, ebx` on the success path while tail-duplicating `mov eax, 0xffffff9c` on the error path.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nID;
    CObjectID(uint32_t nID) : m_nID(nID) {}
};

struct CAnimState {
    void NotifyTarget(const CObjectID& oidTarget);
};

struct CPartyMember {
    uint8_t m_pad00[0x1B8];
    CAnimState* m_pAnimState; // +0x1B8
};

struct CPartyTable {
    int m_nNumMembers; // +0x00

    CPartyMember* GetMember(int nIndex, int bFlag);
};

struct CModule {
    uint8_t m_pad00[0x550];
    CPartyTable* m_pPartyTable; // +0x550
};

struct CVirtualMachine {
    int StackPopObject(uint32_t* pOid);
};

struct CGameServer {
    CModule* GetModuleByObject(const CObjectID& oidObject);
};

struct CGameApp {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine; // +0x9C
    CGameServer* m_pServer;             // +0xA0

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameServer* GetServer() { return m_pServer; }
};

extern CGameApp* g_pGameApp;

struct CNWVirtualMachineCommands {
    int ExecuteCommandNotifyPartyTarget(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandNotifyPartyTarget(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;

    uint32_t oidTarget = 0xFFFFFFFF;
    int nError = 0;

    if (g_pGameApp->GetVirtualMachine()->StackPopObject(&oidTarget)) {
        CModule* pModule = g_pGameApp->GetServer()->GetModuleByObject(CObjectID(oidTarget));
        if (pModule != 0) {
            for (int i = 0; i < pModule->m_pPartyTable->m_nNumMembers; ++i) {
                CPartyMember* pMember = pModule->m_pPartyTable->GetMember(i, 0);
                if (pMember != 0) {
                    pMember->m_pAnimState->NotifyTarget(CObjectID(oidTarget));
                }
            }
        }
    } else {
        nError = -100;
    }

    return nError;
}
