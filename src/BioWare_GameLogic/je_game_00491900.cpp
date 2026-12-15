// Function: je_game_00491900
// Address:  0x00491900 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:32:34.116Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00491900
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandRemoveTrackedEntry implements a BioWare NWScript virtual machine command handler that pops a 32-bit object/entry identifier from the script VM stack and removes the corresponding tracked entry from the AI/object manager.
 * 
 * Parameters & Struct Layout:
 * - `this` (`CNWVirtualMachineCommands*`, `__thiscall` in `ECX`): Script command dispatcher instance.
 * - `nCommandId` (`int`, `[esp+0x4]`): NWScript command opcode identifier (unused in this handler, callee-cleaned via `ret 8`).
 * - `nParameters` (`int`, `[esp+0x8]`): Number of script parameters supplied by the caller (unused in this handler).
 * - `g_pClientExoApp` (`CClientExoApp*`, global application pointer):
 *   - `+0x9c` (`CVirtualMachine* m_pVirtualMachine`): Accessed through inline getter `GetVirtualMachine()`.
 *   - `+0xa8` (`CAiObjectManager* m_pAiObjectManager`): Accessed through inline getter `GetAiObjectManager()`.
 * 
 * Algorithm & Side Effects:
 * 1. Allocates 8 bytes of stack space (`sub esp, 0x8`) for the popped integer (`[esp]`) and the `const uint32_t&` temporary (`[esp+0x4]`).
 * 2. Calls `g_pClientExoApp->GetVirtualMachine()->StackPopInteger(&nObjectId)`. If the pop fails (returns `0`), returns `-100` (`0xffffff9c`, standard Aurora VM stack underflow error code).
 * 3. Converts `nObjectId` to `uint32_t` (materializing the temporary at `[esp+0x4]`) and passes it by `const uint32_t&` to `g_pClientExoApp->GetAiObjectManager()->RemoveTrackedEntry(...)`.
 * 4. Returns `0` (`VM_ERROR_NONE`) on success.
 * 
 * Compiler Codegen:
 * - Under MSVC .NET 2003 (`/O2 /Oy`), routing member access through inline getters (`GetVirtualMachine()`, `GetAiObjectManager()`) shifts the scratch register allocation phase (`eax`/`ecx`/`edx`) to match `mov eax, ds:<addr>; mov ecx, [eax+0x9c]; lea edx, [esp]` and `mov edx, ds:<addr>; lea ecx, [esp+0x4]; mov ecx, [edx+0xa8]` exactly.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutValue);
};

class CAiObjectManager {
public:
    void RemoveTrackedEntry(const uint32_t& rObjectId);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_padA0[0x8];
    CAiObjectManager* m_pAiObjectManager;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CAiObjectManager* GetAiObjectManager() { return m_pAiObjectManager; }
};

extern CClientExoApp* g_pClientExoApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandRemoveTrackedEntry(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandRemoveTrackedEntry(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;
    int nObjectId;
    if (!g_pClientExoApp->GetVirtualMachine()->StackPopInteger(&nObjectId)) {
        return -100;
    }
    g_pClientExoApp->GetAiObjectManager()->RemoveTrackedEntry((uint32_t)nObjectId);
    return 0;
}
