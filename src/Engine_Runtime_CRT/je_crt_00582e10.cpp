// Function: je_crt_00582e10
// Address:  0x00582e10 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:23:52.919Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00582e10
/*
 * Notes:
 * Function role and subsystem:
 * Member method `CPanelStartScene::OnScrollStep` in the GUI start-scene/splash panel subsystem (adjacent to `splash`, `aui1`, `startscene`, and `LabelScene` UI widget strings). It advances the current scene selection index when receiving a positive step delta while scrolling is enabled, then refreshes the scene label.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`CPanelStartScene*`) passed in `ecx` and two 32-bit integer parameters `nUnused` (`[esp+0x4]`) and `nDelta` (`[esp+0x8]`), cleaned up by the callee (`ret 0x8`).
 * - `this + 0xD4`: `int m_nCurrentSceneIndex` (current scene index incremented on step).
 * - `this + 0xE0`: `int m_bScrollEnabled` (non-zero flag enabling scene advancement).
 * 
 * Algorithm and side effects:
 * 1. Checks whether `nDelta > 0` (`cmp DWORD PTR [esp+0x8], 0; jle`).
 * 2. Checks whether `m_bScrollEnabled != 0` (`cmp DWORD PTR [ecx+0xE0], 0; je`).
 * 3. If both hold, increments `m_nCurrentSceneIndex` at `[ecx+0xD4]` by 1 (`add DWORD PTR [ecx+0xD4], 1`) and invokes `CPanelStartScene::UpdateSceneLabel()` (at VA 0x00582B40) on `this`.
 * 
 * Edge cases and compiler codegen:
 * Non-positive deltas (`nDelta <= 0`) or disabled scroll state (`m_bScrollEnabled == 0`) return immediately with no side effects. Under MSVC 7.1 `/O2 /Oy`, the method is frameless and emits 7 instructions cleanly.
 */

class CPanelStartScene {
public:
    unsigned char m_pad00[0xD4];
    int m_nCurrentSceneIndex;
    unsigned char m_padD8[0x8];
    int m_bScrollEnabled;

    void UpdateSceneLabel();
    void OnScrollStep(int nUnused, int nDelta);
};

void CPanelStartScene::OnScrollStep(int nUnused, int nDelta) {
    if (nDelta > 0 && m_bScrollEnabled != 0) {
        m_nCurrentSceneIndex++;
        UpdateSceneLabel();
    }
}
