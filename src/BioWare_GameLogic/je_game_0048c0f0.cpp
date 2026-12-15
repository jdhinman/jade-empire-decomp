// Function: je_game_0048c0f0
// Address:  0x0048c0f0 (196 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:44:57.959Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048c0f0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandTriggerAnimEvent (VA 0x0048c0f0, 196 B, BioWare_GameLogic.cpp) is a BioWare Aurora NWScript VM command handler that pops three script arguments from the virtual machine stack and dispatches a type-3 `CScriptAnimEvent`.
 * 
 * Parameters & Layout:
 * - `this` (ECX, `__thiscall`), `nCommandId` (`[esp+4]`), `nParameters` (`[esp+8]`, callee cleans 8 bytes via `ret 0x8`).
 * - `g_pServerExoApp` (`0x76c924`) provides `CVirtualMachine*` at `+0x9c`.
 * - `CScriptAnimEvent` is 44 (`0x2c`) bytes, allocated via global `operator new` (`0x6b27aa`), constructed with `(3, nParam1, nParam2, oidTarget)` (`0x455bb0`), and dispatched via `Dispatch()` (`0x455ce0`).
 * 
 * Algorithm & Return Values:
 * 1. Sequentially pops two 32-bit integers (`0x694970`) and one 32-bit object/float parameter (`0x6948f0`) into stack locals.
 * 2. If any pop fails (returns 0), immediately returns `-100` (`0xffffff9c`, VM stack underflow/type error) via an inline early-return epilogue.
 * 3. Allocates and constructs `CScriptAnimEvent(3, nParam1, nParam2, oidTarget)` under an SEH unwind state (`0` -> `-1`), invokes `Dispatch()`, and returns `0` (success).
 * 
 * Codegen:
 * Splitting the three VM pop checks into separate `if (!pop) return -100;` statements causes MSVC 7.1 `/O2` to place the shared `-100` error epilogue inline right after the third check (`jne` over the error block) instead of sinking it to the function tail.
 */

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
    int StackPopObject(unsigned int* pObjectId);
};

struct CServerExoApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CServerExoApp* g_pServerExoApp;

class CScriptAnimEvent {
public:
    unsigned char m_aPayload[0x2c];
    CScriptAnimEvent(int nEventType, int nParam1, int nParam2, unsigned int oidTarget);
    void Dispatch();
};

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandTriggerAnimEvent(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandTriggerAnimEvent(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pServerExoApp->m_pVirtualMachine;
    int nParam1;
    int nParam2;
    unsigned int oidTarget;

    if (!pVM->StackPopInteger(&nParam1)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nParam2)) {
        return -100;
    }
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    CScriptAnimEvent* pEvent = new CScriptAnimEvent(3, nParam1, nParam2, oidTarget);
    pEvent->Dispatch();
    return 0;
}
