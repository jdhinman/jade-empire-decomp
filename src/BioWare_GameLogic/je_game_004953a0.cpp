// Function: je_game_004953a0
// Address:  0x004953a0 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:47:43.848Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004953a0
/*
 * Notes:
 * NWScript virtual machine command handler in CNWVirtualMachineCommands that pops an object ID and a boolean/integer flag, looks up the game object, and sets or clears bit 0x4 on the object's flags bitfield at offset +0x4.
 * 
 * Parameters & Struct Layout:
 * - this (CNWVirtualMachineCommands* in ECX), nCommandId (int, unused), nParameters (int, unused), callee-clean ret 0x8.
 * - g_pAppManager (global CAppManager*): CVirtualMachine* m_pVirtualMachine (+0x9c), CGameObjectArray* m_pObjectArray (+0xa0).
 * - CGameObject: uint32_t m_dwFlags at offset +0x4.
 * 
 * Algorithm & Side Effects:
 * - Calls StackPopObject(&oidObject) and StackPopInteger(&nEnable); returns -100 (0xffffff9c) immediately if either pop fails.
 * - Copies oidObject into a local slot and resolves pObj = m_pObjectArray->GetGameObject(&oidCopy).
 * - If pObj is non-null, sets bit 0x4 (pObj->m_dwFlags |= 4) when nEnable != 0, or clears bit 0x4 (pObj->m_dwFlags &= ~4) when nEnable == 0.
 * - Returns 0 on completion.
 * 
 * Compiler Codegen:
 * - Separate if (!StackPop*) statements keep the -100 error return inline, caching m_pObjectArray in a local pointer matches ECX/EDX register assignment, and returning 0 inside the nEnable != 0 branch duplicates the epilogue instead of jumping over the &= ~4 instruction.
 */

#include "je_common.h"

struct CGameObject {
    unsigned char m_pad00[0x4];
    uint32_t m_dwFlags;
};

class CVirtualMachine {
public:
    int StackPopObject(uint32_t* pObjectId);
    int StackPopInteger(int* pValue);
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(uint32_t* pObjectId);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetObjectFlag(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetObjectFlag(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t oidObject;
    int nEnable;
    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nEnable)) {
        return -100;
    }

    uint32_t oidCopy = oidObject;
    CGameObjectArray* pArray = g_pAppManager->m_pObjectArray;
    CGameObject* pObj = pArray->GetGameObject(&oidCopy);
    if (pObj != NULL) {
        if (nEnable != 0) {
            pObj->m_dwFlags |= 4;
            return 0;
        }
        pObj->m_dwFlags &= ~4;
    }

    return 0;
}
