// Function: je_game_00482860
// Address:  0x00482860 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:31:54.172Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482860
/*
 * Notes:
 * Role & Subsystem:
 * NWScript virtual machine command handler in BioWare_GameLogic.cpp (CNWVirtualMachineCommands::ExecuteCommandGetActiveObjectStat). Queries an integer property from the active game object's component interface and pushes the result onto the Aurora NWScript virtual machine stack.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CNWVirtualMachineCommands* (unused inside body).
 * - nCommandId ([ESP+0x04], int), nParameters ([ESP+0x08], int): standard NWScript command dispatch arguments (unused; cleaned via ret 0x8).
 * - Global g_pAppManager (0x76c924): CAppManager* containing:
 *   - +0x9C: CVirtualMachine* m_pVirtualMachine
 *   - +0xA0: CGameWorld* m_pGameWorld
 * - CGameObject: virtual method GetPlayerStats() at vtable offset +0x7C (slot index 31), returning CPlayerStats* with integer field m_nStatValue at offset +0x78.
 * 
 * Algorithm & Side Effects:
 * 1. Loads m_pVirtualMachine (+0x9C) and m_pGameWorld (+0xA0) from g_pAppManager.
 * 2. Calls m_pGameWorld->GetActiveObject() (0x424700) to obtain the active CGameObject*.
 * 3. Calls pObj->GetPlayerStats() (vtable +0x7C); if non-NULL, calls it again and reads the 32-bit integer at offset +0x78; otherwise evaluates to -1.
 * 4. Calls pVM->StackPushInteger(nResult) (0x694cf0) to push the integer onto the NWScript VM stack.
 * 5. Returns 0 (VMERROR_NONE) if StackPushInteger succeeds (non-zero), or -99 (0xFFFFFF9D, VMERROR_STACK_OVERFLOW) if the stack push fails.
 * 
 * Edge Cases & Codegen Details:
 * - Assumes g_pAppManager and GetActiveObject() return non-NULL pointers; gracefully falls back to -1 if the virtual component accessor at +0x7C returns NULL.
 * - Compiled with MSVC 7.1 (/O2): uses __thiscall (ret 0x8), caches pVM in EDI and pObj in ESI, emits `or eax, -1` for the -1 fallback, and branchlessly converts the boolean return of StackPushInteger into {0, -99} via `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d`.
 */

#include "je_common.h"

struct CPlayerStats {
    unsigned char m_pad00[0x78];
    int m_nStatValue;
};

class CGameObject {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual CPlayerStats* GetPlayerStats();
};

class CGameWorld {
public:
    CGameObject* GetActiveObject();
};

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameWorld* m_pGameWorld;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetActiveObjectStat(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetActiveObjectStat(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CGameObject* pObj = g_pAppManager->m_pGameWorld->GetActiveObject();
    int nResult = pObj->GetPlayerStats() ? pObj->GetPlayerStats()->m_nStatValue : -1;
    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
