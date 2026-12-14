// Function: je_game_00486fe0
// Address:  0x00486fe0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:26.161Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00486fe0
/*
 * Notes:
 * Implements the NWScript virtual machine command GetIsObjectValid in CNWVirtualMachineCommands (BioWare_GameLogic.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking (int nCommandId, int nParameters), cleaning 8 bytes on return (ret 0x8).
 * - Accesses global CAppManager* g_pAppManager (0x76c924): m_pVirtualMachine at +0x9c and m_pObjectArray at +0xa0.
 * 
 * Algorithm & Side Effects:
 * 1. Pops an object ID (uint32_t) from the NWScript VM stack via CVirtualMachine::StackPopObject(&oidObject). If the pop fails, returns error code -100 (0xffffff9c).
 * 2. Copies the object ID into a lookup local (oidLookup) and resolves it through CGameObjectArray::GetGameObject(&oidLookup, &pObj).
 * 3. Sets bValid = 1 if the array lookup returns the success status byte (g_nObjectArraySuccess at 0x6e8470) and the resolved CGameObject* pointer is non-NULL; otherwise leaves bValid = 0.
 * 4. Pushes bValid onto the VM stack via CVirtualMachine::StackPushInteger(bValid), returning 0 on success or -99 (0xffffff9d) on stack push failure.
 * 
 * Compiler Codegen Notes:
 * - The boolean ternary return pVM->StackPushInteger(bValid) ? 0 : -99 compiles to the branchless neg eax; sbb eax,eax; and eax,0x63; add eax,0xffffff9d idiom.
 */

#include "je_common.h"

struct CGameObject;

struct CVirtualMachine {
    int StackPopObject(uint32_t* pObjectId);
    int StackPushInteger(int nValue);
};

struct CGameObjectArray {
    uint8_t GetGameObject(uint32_t* pObjectId, CGameObject** ppObject);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;
extern uint8_t g_nObjectArraySuccess;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetIsObjectValid(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetIsObjectValid(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t oidObject;
    int bValid = 0;
    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }
    uint32_t oidLookup = oidObject;
    CGameObject* pObj;
    CGameObjectArray* pArray = g_pAppManager->m_pObjectArray;
    if (pArray->GetGameObject(&oidLookup, &pObj) == g_nObjectArraySuccess && pObj != NULL) {
        bValid = 1;
    }
    return pVM->StackPushInteger(bValid) ? 0 : -99;
}
