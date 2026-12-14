// Function: je_game_0049a660
// Address:  0x0049a660 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:49:38.760Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049a660
/*
 * Notes:
 * Subsystem: NWScript Virtual Machine / Mini-Game Query Commands (`CNWVirtualMachineCommands::ExecuteCommandQueryMiniGameFlag`).
 * 
 * Role:
 * Dispatches four contiguous NWScript virtual machine commands (`405`–`408`) that query boolean state flags on the global `CMiniGameManager`, pushing the resulting `0`/`1` integer onto the VM stack. Logs an `"Invalid command"` diagnostic if an unrecognized command ID reaches the handler.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX`, unused).
 * - `int nCommandId` (`[esp+0xc]`): NWScript command ID switched over `405..408` (offset by `-405` / `0xfffffe6b` into a 4-entry jump table at `0x49a704`).
 * - `int nParameters` (`[esp+0x10]`, unused; `ret 0x8`).
 * - Global `g_pClientExoApp` (`0x76c924`):
 *   - `+0x9c`: `CVirtualMachine* m_pVirtualMachine` (`StackPushInteger` `0x694940`).
 *   - `+0xd0`: `CMiniGameManager* m_pMiniGameManager` (query methods `0x4a5f40`, `0x4a5fa0`, `0x4a5f60`, `0x4a5f80`).
 * - Global `g_pDebugLogSystem` (`0x76c588`): `+0x08` -> `LogError(27405, ".\\vmachinecommands.cpp", "Invalid command")` (`0x5a3290`).
 * 
 * Algorithm & Side Effects:
 * 1. Fetches `pMgr = m_pMiniGameManager` and `pVM = m_pVirtualMachine`, initializing `nResult = 0`.
 * 2. If `pMgr != 0`, switches on `nCommandId`: cases `405`–`408` call the corresponding query method and set `nResult = 1` when non-zero; `default` logs `"Invalid command"` at `.\vmachinecommands.cpp:27405`.
 * 3. Pushes `nResult` via `pVM->StackPushInteger(nResult)` and returns `0` on success or `-99` (`0xffffff9d`) on push failure.
 * 
 * Edge Cases & Codegen:
 * - Safely pushes `0` when `m_pMiniGameManager` is null.
 * - Four contiguous switch cases emit a dense 4-entry indirect jump table (`add eax, -405; cmp eax, 3; ja default; jmp [eax*4+table]`), and the push-result check compiles branchlessly to `neg eax; sbb eax, eax; and eax, 0x63; add eax, -99`.
 */

class CDebugLogWriter {
public:
    void LogError(int nLine, const char* szFile, const char* szMessage);
};

struct CDebugLogSystem {
    unsigned char m_pad00[0x08];
    CDebugLogWriter* m_pWriter;
};

extern CDebugLogSystem* g_pDebugLogSystem;

class CMiniGameManager {
public:
    int IsStateFlagA();
    int IsStateFlagB();
    int IsStateFlagC();
    int IsStateFlagD();
};

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

struct CClientExoApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_padA0[0x30];
    CMiniGameManager* m_pMiniGameManager;
};

extern CClientExoApp* g_pClientExoApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandQueryMiniGameFlag(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandQueryMiniGameFlag(int nCommandId, int nParameters) {
    CMiniGameManager* pMgr = g_pClientExoApp->m_pMiniGameManager;
    CVirtualMachine* pVM = g_pClientExoApp->m_pVirtualMachine;
    int nResult = 0;

    if (pMgr != 0) {
        switch (nCommandId) {
        case 405:
            if (pMgr->IsStateFlagA()) {
                nResult = 1;
            }
            break;
        case 406:
            if (pMgr->IsStateFlagB()) {
                nResult = 1;
            }
            break;
        case 407:
            if (pMgr->IsStateFlagC()) {
                nResult = 1;
            }
            break;
        case 408:
            if (pMgr->IsStateFlagD()) {
                nResult = 1;
            }
            break;
        default:
            g_pDebugLogSystem->m_pWriter->LogError(27405, ".\\vmachinecommands.cpp", "Invalid command");
            break;
        }
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
