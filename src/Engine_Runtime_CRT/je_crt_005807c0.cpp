// Function: je_crt_005807c0
// Address:  0x005807c0 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:00:41.471Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005807c0
/*
 * Notes:
 * Subsystem: GUI Character/Stats Screen Update Loop (Engine_Runtime_CRT.cpp).
 * Role: Polls two bound target stat values against the currently displayed values in embedded left and right stat panels, updating each panel and triggering a layout refresh whenever either value changed, before chaining to the base screen update.
 * 
 * Parameters & Key Struct Offsets (`CGuiCharacterScreen*` in `ecx`):
 * - `+0xd4`: `CGuiStatPanel m_leftPanel` (size `0x54c`; `m_nDisplayedValue` at internal `+0x4f0` = outer `+0x5c4`).
 * - `+0x620`: `CGuiStatPanel m_rightPanel` (size `0x54c`; `m_nDisplayedValue` at internal `+0x4f0` = outer `+0xb10`).
 * - `+0x1400`: `int m_nLeftTargetValue` (compared against `+0x5c4`).
 * - `+0x140c`: `int m_nRightTargetValue` (compared against `+0xb10`).
 * - `nDelta`: frame update parameter forwarded to `CGuiBaseScreen::UpdateBase(nDelta)` (`0x51c9c0`).
 * 
 * Algorithm & Side Effects:
 * Initializes `bool bChanged = false`. If `m_nLeftTargetValue != m_leftPanel.m_nDisplayedValue`, calls `m_leftPanel.SetValue(&m_nLeftTargetValue, 0, 0, 1, 1)` (`0x523c40`) and sets `bChanged = true`. Independently checks `m_nRightTargetValue != m_rightPanel.m_nDisplayedValue`; if different, calls `m_rightPanel.SetValue(&m_nRightTargetValue, 0, 0, 1, 1)` and jumps directly into `RefreshStatsLayout()` (`0x580420`), skipping the redundant `bChanged` test (MSVC jump-threading optimization). If `bChanged` was set by the left panel alone, also calls `RefreshStatsLayout()`. Always finishes by invoking `UpdateBase(nDelta)`. Modders extending character-sheet widgets can hook `RefreshStatsLayout` or monitor `+0x1400`/`+0x140c` to react to stat changes.
 */

class CGuiStatPanel {
public:
    unsigned char m_pad00[0x4f0];
    int m_nDisplayedValue;            // +0x4f0 (0xd4 + 0x4f0 = 0x5c4; 0x620 + 0x4f0 = 0xb10!)
    unsigned char m_pad4f4[0x58];     // total size 0x54c (0xd4 + 0x54c = 0x620!)

    void SetValue(int* pValue, int nArg1, int nArg2, int nArg3, int nArg4);
};

class CGuiBaseScreen {
public:
    void UpdateBase(int nDelta);
};

class CGuiCharacterScreen : public CGuiBaseScreen {
public:
    unsigned char m_pad00[0xd4];
    CGuiStatPanel m_leftPanel;        // +0xd4 (m_nDisplayedValue at +0x5c4)
    CGuiStatPanel m_rightPanel;       // +0x620 (m_nDisplayedValue at +0xb10)
    unsigned char m_padb6c[0x894];
    int m_nLeftTargetValue;           // +0x1400
    unsigned char m_pad1404[0x8];
    int m_nRightTargetValue;          // +0x140c

    void RefreshStatsLayout();
    void UpdateScreen(int nDelta);
};

void CGuiCharacterScreen::UpdateScreen(int nDelta) {
    int bChanged = 0;
    if (m_nLeftTargetValue != m_leftPanel.m_nDisplayedValue) {
        m_leftPanel.SetValue(&m_nLeftTargetValue, 0, 0, 1, 1);
        bChanged = 1;
    }
    if (m_nRightTargetValue != m_rightPanel.m_nDisplayedValue) {
        m_rightPanel.SetValue(&m_nRightTargetValue, 0, 0, 1, 1);
        bChanged = 1;
    }
    if (bChanged) {
        RefreshStatsLayout();
    }
    UpdateBase(nDelta);
}
