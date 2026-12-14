// Function: je_game_004091d0
// Address:  0x004091d0 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:39:23.829Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004091d0
/*
 * Notes:
 * CGameModule::ClearSubManager (0x004091d0, 18 B) is a null-guarded helper method on the game module/world controller that resets or clears an owned subsystem stored at offset +0xac by invoking its reset method with argument 0.
 * 
 * Parameters & struct layout:
 * - `__thiscall` taking no arguments (`this` in `ecx`, `ret` with 0 stack cleanup).
 * - `CGameModule`: holds `CSubManager* m_pSubManager` at offset `+0xac`.
 * - `CSubManager::ResetState(int)` (`0x00434010`): `__thiscall` method taking a single `int` flag/mode parameter (`ret 0x4` callee cleanup).
 * 
 * Algorithm & side effects:
 * 1. Loads `ecx = m_pSubManager` (`mov ecx, DWORD PTR [ecx+0xac]`) and tests for null (`test ecx, ecx`).
 * 2. If null, returns immediately (`je ret`).
 * 3. If non-null, pushes `0` and calls `CSubManager::ResetState(0)` before returning.
 * 
 * Codegen notes:
 * Because `ResetState` is a `__thiscall` callee taking a constant `0` argument, MSVC 7.1 `/O2` loads `m_pSubManager` directly into `ecx`, guards with `test ecx, ecx; je`, and emits `push 0; call; ret` in 18 bytes.
 */

struct CSubManager {
    void ResetState(int nFlags);
};

struct CGameModule {
    unsigned char m_pad00[0xac];
    CSubManager* m_pSubManager; // +0xac

    void ClearSubManager();
};

void CGameModule::ClearSubManager() {
    if (m_pSubManager != 0) {
        m_pSubManager->ResetState(0);
    }
}
