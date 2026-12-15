// Function: je_game_00484620
// Address:  0x00484620 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:35:27.410Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484620
/*
 * Notes:
 * CVirtualMachineCmdImplementer::ExecuteCommandGetModuleStatus (0x00484620) implements an NWScript virtual machine command handler that queries a single status byte at offset +0x1144 of the active game module, maps the sentinel value 0xFF to -1, and pushes the resulting integer onto the NWScript VM stack.
 * 
 * Subsystem & Globals:
 * Part of the BioWare NWScript command implementer (BioWare_GameLogic.cpp).
 * - g_pAppManager (0x0076c924): global application manager singleton
 *   - +0x9C m_pVirtualMachine (CVirtualMachine*): NWScript VM; StackPushInteger(int32_t) at 0x00694940
 *   - +0xA0 m_pGameWorld (CGameWorld*): active game world; GetActiveModule() at 0x00424700
 * - CGameModule +0x1144 m_nStatusByte (uint8_t): 8-bit status/index value (0xFF denotes unset/invalid).
 * 
 * Parameters & Return:
 * - this (ECX): CVirtualMachineCmdImplementer* (unused)
 * - nCommandId, nNumParameters (stack args, __thiscall, ret 0x8): standard NWScript handler signature
 * - Returns int32_t (EAX): 0 on VM stack push success, or -99 (0xFFFFFF9D, VM stack error) on failure.
 * 
 * Codegen Notes:
 * Caching g_pAppManager->m_pVirtualMachine in a local pointer before calling GetActiveModule() causes MSVC 7.1 (/O2) to preserve it in ESI across the call. Zero-extending m_nStatusByte via movzx, mapping 0xFF to -1 via or eax, -1, and converting the boolean return of StackPushInteger to {0, -99} via neg/sbb/and 0x63/add 0xffffff9d matches all 18 instructions exactly.
 */

#include "je_common.h"

struct CGameModule {
    uint8_t m_pad0000[0x1144];
    uint8_t m_nStatusByte;
};

class CVirtualMachine {
public:
    int32_t StackPushInteger(int32_t nValue);
};

class CGameWorld {
public:
    CGameModule* GetActiveModule();
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameWorld* m_pGameWorld;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCmdImplementer {
public:
    int32_t ExecuteCommandGetModuleStatus(int32_t nCommandId, int32_t nNumParameters);
};

int32_t CVirtualMachineCmdImplementer::ExecuteCommandGetModuleStatus(int32_t nCommandId, int32_t nNumParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CGameModule* pModule = g_pAppManager->m_pGameWorld->GetActiveModule();
    int32_t nValue = pModule->m_nStatusByte;
    if (nValue == 0xFF) {
        nValue = -1;
    }
    return pVM->StackPushInteger(nValue) ? 0 : -99;
}
