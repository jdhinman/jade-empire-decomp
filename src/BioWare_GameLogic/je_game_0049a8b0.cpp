// Function: je_game_0049a8b0
// Address:  0x0049a8b0 (191 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:08:38.101Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049a8b0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandCreateDefaultEffect (VA 0x0049a8b0, 191 B, BioWare_GameLogic.cpp) is an Aurora NWScript VM command handler that optionally consumes an object argument when invoked with command ID `0x30c` (780), constructs a default `CScriptEffect`, and pushes it onto the VM stack as engine structure type `0`.
 * 
 * Parameters & Layout:
 * - `this` (ECX, `__thiscall`), `nCommandId` (`[esp+4]`), `nParameters` (`[esp+8]`, callee cleans 8 bytes via `ret 0x8`).
 * - `g_pServerExoApp` (`0x76c924`) provides `CVirtualMachine*` at `+0x9c`.
 * - Stack frame (`0x104` bytes, no `/GS` cookie): 4-byte `oidTarget` at `[esp+0x4]` and 256-byte (`0x100`) `CScriptEffect` at `[esp+0x8]` (constructed by `0x50f480(1)`, destroyed by `0x50f7d0` under SEH state `0` -> `-1`).
 * 
 * Algorithm & Return Values:
 * 1. If `nCommandId == 0x30c`, pops an object ID via `StackPopObject` (`0x6948f0`); on failure returns `-100` (`0xffffff9c`) via an inline early-return epilogue.
 * 2. Constructs `CScriptEffect effect(1)`, pushes it via `StackPushEngineStructure(0, &effect)` (`0x694c40`), and destroys `effect`.
 * 3. Returns `0` on push success or `-99` (`0xffffff9d`) on push failure, compiled branchlessly via `neg esi; sbb esi, esi; and esi, 0x63; add esi, 0xffffff9d`.
 */

class CScriptEffect {
public:
    int m_aFields[0x40];
    CScriptEffect(int nInitFlag);
    ~CScriptEffect();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjectId);
    int StackPushEngineStructure(int nStructType, void* pStruct);
};

struct CServerExoApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CServerExoApp* g_pServerExoApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandCreateDefaultEffect(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandCreateDefaultEffect(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pServerExoApp->m_pVirtualMachine;
    if (nCommandId == 0x30c) {
        unsigned int oidTarget;
        if (!pVM->StackPopObject(&oidTarget)) {
            return -100;
        }
    }
    CScriptEffect effect(1);
    return pVM->StackPushEngineStructure(0, &effect) ? 0 : -99;
}
