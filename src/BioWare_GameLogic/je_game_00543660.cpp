// Function: je_game_00543660
// Address:  0x00543660 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:22:36.951Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00543660
/*
 * Notes:
 * COptionsMenuPanel::ApplyAndCommitOptions (BioWare_GameLogic.cpp, 60 bytes, __thiscall, ret 0x8) synchronizes a menu panel's staged 12,960-byte (`0x32a0`) options structure, copies it into the global application options block, and invokes the panel's post-commit handler with both callback parameters.
 * 
 * Parameters (stack, callee-cleaned via `ret 0x8`):
 * - `this` (ECX): `COptionsMenuPanel*` instance.
 * - `nParam0` (`[esp+0x4]`): `int` first parameter forwarded to `OnSettingsCommitted`.
 * - `nParam1` (`[esp+0x8]`): `int` second parameter forwarded to `OnSettingsCommitted`.
 * 
 * Key Struct & Global Offsets:
 * - `COptionsMenuPanel+0x34c0`: `m_PendingOptions` (`CGameOptionsData`, `0xca8` DWORDs = `0x32a0` bytes).
 * - `g_pGameApp` (VA `0x0076c924`): global `CGameApp*` pointer; `m_Options` (`CGameOptionsData`) sits at offset `+0x604`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `m_PendingOptions.SynchronizeValues()` (VA `0x00594d30`, `__thiscall` with `ecx = this+0x34c0`).
 * 2. Performs a full aggregate struct assignment `g_pGameApp->m_Options = m_PendingOptions` (`0xca8` DWORDs via `rep movsd`).
 * 3. Calls `this->OnSettingsCommitted(nParam0, nParam1)` (VA `0x005435e0`, `__thiscall`).
 * 
 * Compiler Codegen Notes:
 * - MSVC 7.1 `/O2` keeps `this` in `ebx` and `&m_PendingOptions` in `esi`, emits an inline `rep movsd` with `ecx = 0xca8` and `edi = g_pGameApp + 0x604`, interleaves loading `nParam1` (`[esp+0x14]`) before the copy, and forwards both args to `0x5435e0`, matching all 21 instructions and 60 bytes with stack_delta 0.
 */

struct CGameOptionsData {
    void SynchronizeValues();

    unsigned int m_aOptionWords[0xca8];
};

struct CGameApp {
    unsigned char m_padBeforeOptions[0x604];
    CGameOptionsData m_Options;
};

extern CGameApp* g_pGameApp;

class COptionsMenuPanel {
public:
    void OnSettingsCommitted(int nParam0, int nParam1);
    void ApplyAndCommitOptions(int nParam0, int nParam1);

    unsigned char m_padBeforeOptions[0x34c0];
    CGameOptionsData m_PendingOptions;
};

void COptionsMenuPanel::ApplyAndCommitOptions(int nParam0, int nParam1) {
    m_PendingOptions.SynchronizeValues();
    g_pGameApp->m_Options = m_PendingOptions;
    OnSettingsCommitted(nParam0, nParam1);
}
