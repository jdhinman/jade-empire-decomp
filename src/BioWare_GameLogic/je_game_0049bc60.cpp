// Function: je_game_0049bc60
// Address:  0x0049bc60 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:17:57.312Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049bc60
/*
 * Notes:
 * Role & Subsystem:
 * CVirtualMachineCommands::ExecuteSetLetterbox is an NWScript VM command handler in BioWare's game logic layer (BioWare_GameLogic / scripting VM commands). It pops an integer mode parameter from the VM stack, toggles the renderer/camera feature on or off, and selects the corresponding active mode level (4 for >= 4, otherwise 2) when enabled.
 * 
 * Parameters & Key Struct Layout:
 * - this (CVirtualMachineCommands*, ecx): Script command handler instance (unused inside body).
 * - nCommandId, nNumParams (int): Standard NWScript command handler parameters (ret 0x8).
 * - Global g_pAppManager (CAppManager*): Exposes CVirtualMachine* at +0x9c via inline GetVirtualMachine().
 * 
 * Algorithm & Side Effects:
 * 1. Initializes local int nMode = 0 and calls g_pAppManager->GetVirtualMachine()->StackPopInt(&nMode); returns -100 (0xffffff9c) on pop failure.
 * 2. Invokes SetLetterboxEnabled(nMode != 0) as a bool parameter.
 * 3. If nMode != 0, calls SetLetterboxMode(4) when nMode >= 4 or SetLetterboxMode(2) otherwise.
 * 4. Returns 0 on success.
 * 
 * Compiler Codegen Details:
 * Declaring SetLetterboxEnabled(bool) emits cmp DWORD PTR [esp], 0; setne al; push eax without zero-extending via xor edx, edx, and routing the VM lookup through inline CAppManager::GetVirtualMachine() assigns eax/edx to the global load and address-of-local, matching all 34 instructions under MSVC 7.1 (/O2).
 */

class CVirtualMachine {
public:
    int StackPopInt(int* pOut);
};

class CAppManager {
public:
    int m_nPad0[39];
    CVirtualMachine* m_pVirtualMachine;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
};

extern CAppManager* g_pAppManager;

void __cdecl SetLetterboxEnabled(bool bEnabled);
void __cdecl SetLetterboxMode(int nMode);

class CVirtualMachineCommands {
public:
    int ExecuteSetLetterbox(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteSetLetterbox(int nCommandId, int nNumParams) {
    int nMode = 0;
    if (!g_pAppManager->GetVirtualMachine()->StackPopInt(&nMode)) {
        return -100;
    }
    SetLetterboxEnabled(nMode != 0);
    if (nMode != 0) {
        if (nMode >= 4) {
            SetLetterboxMode(4);
            return 0;
        }
        SetLetterboxMode(2);
    }
    return 0;
}
