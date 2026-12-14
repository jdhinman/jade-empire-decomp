// Function: je_game_00681db0
// Address:  0x00681db0 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:36:42.448Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681db0
/*
 * Notes:
 * CGameWorldState::DispatchStateUpdate (BioWare_GameLogic.cpp, VA 0x00681db0, 33 bytes) is a thin __thiscall forwarding wrapper that passes the state handle at +0x20de0, a pointer to the state payload at +0x20de4, and the caller-supplied parameter to the global game-logic manager singleton.
 * 
 * Role & Subsystem:
 * Belongs to the BioWare game-logic subsystem (`BioWare_GameLogic.cpp`). Bridges an owning large world/state object (over 134 KB in size) with the global manager singleton stored at 0x0076c92c (`g_pGameLogicManager`).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): pointer to the `CGameWorldState` instance.
 * - `nParam` (`[esp+0x4]`, 4 bytes, callee-cleaned via `ret 0x4`): 32-bit request parameter forwarded as the third argument.
 * - `+0x20de0` (`m_nStateHandle`): 32-bit handle/identifier passed by value as the first argument.
 * - `+0x20de4` (`m_nStateData`): embedded member whose address (`this + 0x20de4`) is passed as the second argument.
 * - `g_pGameLogicManager` (0x0076c92c): global pointer to the `CGameLogicManager` singleton loaded into ECX for the callee.
 * 
 * Algorithm & Side Effects:
 * Pushes `nParam`, loads `m_nStateHandle` into EAX and `&m_nStateData` into EDX, loads `g_pGameLogicManager` into ECX, pushes EDX and EAX, and invokes `CGameLogicManager::ProcessSubsystemRequest` (0x0066f490). Returns immediately after the callee cleans its 12-byte argument frame.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. Interleaves loading `m_nStateHandle` and `lea edx, [ecx+0x20de4]` before overwriting `ecx` with `g_pGameLogicManager`, then cleans its own 4-byte parameter with `ret 0x4`.
 */

class CGameLogicManager {
public:
    void ProcessSubsystemRequest(int nHandle, void* pData, int nParam);
};

extern CGameLogicManager* g_pGameLogicManager;

class CGameWorldState {
public:
    unsigned char m_pad00000[0x20de0];
    int m_nStateHandle;
    int m_nStateData;

    void DispatchStateUpdate(int nParam);
};

void CGameWorldState::DispatchStateUpdate(int nParam) {
    g_pGameLogicManager->ProcessSubsystemRequest(m_nStateHandle, &m_nStateData, nParam);
}
