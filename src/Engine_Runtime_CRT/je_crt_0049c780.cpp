// Function: je_crt_0049c780
// Address:  0x0049c780 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:07.398Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049c780
/*
 * Notes:
 * BioWare Aurora Engine NWScript command handler `CScriptCommandHandler::ExecuteRefreshWorldCmd(int nCommandId, int nNumParams)` (20 bytes, `__thiscall`, `ret 0x8`).
 * 
 * Role & Subsystem:
 * Zero-parameter NWScript virtual machine command handler that dispatches directly to the server application subsystem (`CServerExoApp`) to refresh or update world state.
 * 
 * Parameters & Key Struct Offsets:
 * - `nCommandId`, `nNumParams`: Standard NWScript command dispatch arguments (unused by the handler body).
 * - `g_pAppManager` (`0x0076C924`): Global application manager singleton.
 *   - `+0xA0`: `CServerExoApp* m_pServerExoApp` — server application instance; invokes member function at `0x00428350`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `g_pAppManager->m_pServerExoApp` into `ecx`.
 * 2. Calls `CServerExoApp::RefreshWorldState()` (`0x00428350`).
 * 3. Clears `eax` to return `0` (`VM_SUCCESS`) and cleans 8 bytes of stack arguments (`ret 0x8`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` generates a frameless 5-instruction sequence (`mov eax, [g_pAppManager]; mov ecx, [eax+0xa0]; call; xor eax, eax; ret 8`).
 */

class CServerExoApp { public: void RefreshWorldState(); };
class CAppManager { public: unsigned char m_pad00[0xA0]; CServerExoApp* m_pServerExoApp; };
extern CAppManager* g_pAppManager;
class CScriptCommandHandler { public: int ExecuteRefreshWorldCmd(int nCommandId, int nNumParams); };
int CScriptCommandHandler::ExecuteRefreshWorldCmd(int nCommandId, int nNumParams)
{
    g_pAppManager->m_pServerExoApp->RefreshWorldState();
    return 0;
}
