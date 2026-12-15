// Function: je_game_00480c30
// Address:  0x00480c30 (92 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:11:53.296Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00480c30
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandRemoveTimedEffect(int nCommandId, int nParameters) is an NWScript virtual machine command handler in BioWare_GameLogic.cpp that pops a target object handle and an integer effect index from the VM execution stack and dispatches them to the engine's timed-effect removal routine.
 * 
 * Parameters & Layout:
 * - this (ECX): CNWVirtualMachineCommands instance (unused in this handler).
 * - nCommandId ([esp+0x4]), nParameters ([esp+0x8]): Standard NWScript command handler arguments, cleaned via ret 0x8.
 * - Global g_pAppManager: Pointer to the application manager singleton; offset +0x9C holds CNWVirtualMachine* m_pVirtualMachine.
 * - Stack locals (0x8-byte frame): CGameObjectId idTarget (4-byte handle wrapper with an inline copy constructor) and int nEffectIndex.
 * 
 * Algorithm & Side Effects:
 * 1. Loads the active CNWVirtualMachine pointer from g_pAppManager->m_pVirtualMachine.
 * 2. Pops a script object identifier (VM type tag 0x6) via StackPopObject(&idTarget); returns -100 (0xFFFFFF9C, VM stack underflow/type error) on failure.
 * 3. Pops an integer (VM type tag 0x3) via StackPopInteger(&nEffectIndex); returns -100 on failure.
 * 4. Calls RemoveTimedEffectByIndex(idTarget, nEffectIndex, 0) using __cdecl (caller cleans 0xC bytes) and returns 0 to indicate command success.
 * 
 * Edge Cases & Codegen:
 * Splitting the two pop checks into separate early-return if statements causes MSVC 7.1 /O2 /Oy to place the -100 return epilogue inline between the second branch and the helper call. Declaring an inline copy constructor on the 4-byte CGameObjectId struct reproduces MSVC's exact argument-slot construction sequence (push ecx; mov ecx, [esp+0x14]; mov eax, esp; mov [eax], ecx).
 */

struct CGameObjectId {
    unsigned int m_nId;

    CGameObjectId() {}
    CGameObjectId(const CGameObjectId& other) : m_nId(other.m_nId) {}
};

class CNWVirtualMachine {
public:
    int StackPopObject(CGameObjectId* pObjectId);
    int StackPopInteger(int* pnValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CNWVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

extern void RemoveTimedEffectByIndex(CGameObjectId idTarget, int nEffectIndex, int bForce);

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandRemoveTimedEffect(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandRemoveTimedEffect(int nCommandId, int nParameters)
{
    CNWVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CGameObjectId idTarget;
    int nEffectIndex;

    if (!pVM->StackPopObject(&idTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nEffectIndex)) {
        return -100;
    }

    RemoveTimedEffectByIndex(idTarget, nEffectIndex, 0);
    return 0;
}
