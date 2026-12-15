// Function: je_game_0049a620
// Address:  0x0049a620 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:49:43.879Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049a620
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandGetPCAlignment(int nCommandId, int nParameters) implements the deprecated NWScript virtual machine command `GetPCAlignment` (`vmachinecommands.cpp`, line 27335 / `0x6ac7`).
 * 
 * Parameters and globals:
 * - Implicit `this` (`ECX`), `nCommandId` (`[esp+0x4]`), and `nParameters` (`[esp+0x8]`): standard `__thiscall` VM command handler signature (`ret 0x8`); none of the three inputs are read by this stub.
 * - `g_pExoBase` (`0x76c588`): provides `m_pExoDebug` at offset `+0x8` for assertion logging (`0x5a3290`).
 * - `g_pAppManager` (`0x76c924`): provides `m_pVirtualMachine` (`CVirtualMachine*`) at offset `+0x9c`.
 * 
 * Behavior and return value:
 * 1. Caches `pVM = g_pAppManager->m_pVirtualMachine` in `ESI`.
 * 2. Triggers a debug assertion warning that `GetPCAlignment` is deprecated (`.\vmachinecommands.cpp`, line 27335).
 * 3. Pushes the sentinel integer `127` (`0x7f`) onto the NWScript VM stack via `CVirtualMachine::StackPushInteger` (`0x694940`).
 * 4. Returns `0` (`VM_SUCCESS`) if the push succeeded, or `-99` (`0xffffff9d`) on stack push failure.
 * 
 * Codegen notes:
 * MSVC .NET 2003 (`/O2`) interleaves the `g_pExoBase` and `g_pAppManager` loads before `Assert`, then lowers `if (!pVM->StackPushInteger(127)) return -99; return 0;` into branchless arithmetic (`neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d`).
 */

struct CExoDebug
{
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase
{
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

struct CVirtualMachine
{
    int StackPushInteger(int nValue);
};

struct CAppManager
{
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
};

extern CExoBase* g_pExoBase;
extern CAppManager* g_pAppManager;

class CVirtualMachineCommands
{
public:
    int ExecuteCommandGetPCAlignment(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandGetPCAlignment(int nCommandId, int nParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    g_pExoBase->m_pExoDebug->Assert(27335, ".\\vmachinecommands.cpp", "GetPCAlignment command should not be used! Use Get");
    if (!pVM->StackPushInteger(127))
    {
        return -99;
    }
    return 0;
}
