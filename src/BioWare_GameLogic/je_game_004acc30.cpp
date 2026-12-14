// Function: je_game_004acc30
// Address:  0x004acc30 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:45:48.310Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004acc30
/*
 * Notes:
 * CCreatureFlagHolder::SetFlagState (0x004acc30, 20 B) stores a byte state value at `+0x3c` and synchronizes a normalized 32-bit boolean flag at `+0x04`.
 * 
 * Subsystem & Role:
 * Part of the Aurora creature/game-object state management layer. Records the raw byte parameter `bFlag` in `m_bRawFlag` (`+0x3c`) while writing the canonical `0`/`1` boolean result `(bFlag != 0)` into `m_bActive` (`+0x04`).
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): `CCreatureFlagHolder` instance.
 * - `bFlag` (`[esp+0x04]`): 8-bit input flag (cleaned via `ret 0x4`).
 * - `this + 0x04` (`m_bActive`): 32-bit integer set to `1` if `bFlag != 0`, else `0`.
 * - `this + 0x3c` (`m_bRawFlag`): 8-bit field storing `bFlag` verbatim.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `bFlag` into `al`, tests `al != 0`, and materializes `0` or `1` into `edx` via `xor edx, edx; test al, al; setne dl`.
 * 2. Stores `al` to `[ecx + 0x3c]` and `edx` to `[ecx + 0x04]`, then returns via `ret 0x4`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits a branchless 7-instruction, 20-byte leaf `__thiscall` setter with zero stack frame overhead.
 */

class CCreatureFlagHolder {
public:
    unsigned char m_pad00[0x04];
    int m_bActive;
    unsigned char m_pad08[0x34];
    unsigned char m_bRawFlag;

    void SetFlagState(unsigned char bFlag);
};

void CCreatureFlagHolder::SetFlagState(unsigned char bFlag) {
    m_bRawFlag = bFlag;
    m_bActive = (bFlag != 0);
}
