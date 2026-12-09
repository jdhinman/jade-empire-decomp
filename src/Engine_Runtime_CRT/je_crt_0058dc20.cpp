// Function: je_crt_0058dc20
// Address:  0x0058dc20 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:18:33.551Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058dc20
/*
 * Notes:
 * Subsystem: GUI Dual-Tab Panel Update (`CGuiDualPanel`, `CGuiBasePanel`).
 * 
 * Role: `CGuiDualPanel::UpdatePanel(float fDeltaTime)` (`__thiscall`, 1 stack parameter) synchronizes whichever of two panel tabs (`0` or `1`) is currently active whenever `m_bNeedsUpdate` is set, caching the last applied selection per tab in globals and invalidating the inactive tab's cache (`-2`), then calls `CGuiBasePanel::Update`.
 * 
 * Parameters & Key Struct Offsets & Globals:
 * - `this` (`ecx`, preserved in `esi`): Dual-tab panel instance.
 *   - `+0xd4`: `int m_nActiveTab` (`0` or `1`).
 *   - `+0x24a0`: `int m_bNeedsUpdate` — cleared to `0` once handled.
 * - Globals: `g_nLastTab0Selection` (`0x75b92c`), `g_nLastTab1Selection` (`0x75b928`), both invalidated with `-2` (`0xfffffffe`).
 * - Methods: `GetTab0Selection` (`0x58c700`), `ApplyTab0Selection` (`0x58c900`), `GetTab1Selection` (`0x58c820`), `ApplyTab1Selection` (`0x58cb30`), `CGuiBasePanel::Update` (`0x51c9c0`).
 * - `fDeltaTime` (`[esp+0x8]`): Frame elapsed time forwarded to `CGuiBasePanel::Update`.
 * 
 * Algorithm & Side Effects:
 * 1. If `m_bNeedsUpdate != 0`:
 *    - If `m_nActiveTab == 0`: clears `m_bNeedsUpdate = 0`, reads `nSel = GetTab0Selection()`, calls `ApplyTab0Selection(nSel)` and updates `g_nLastTab0Selection = nSel` if changed, and resets `g_nLastTab1Selection = -2`.
 *    - Else if `m_nActiveTab == 1`: clears `m_bNeedsUpdate = 0`, reads `nSel = GetTab1Selection()`, calls `ApplyTab1Selection(nSel)` and updates `g_nLastTab1Selection = nSel` if changed, and resets `g_nLastTab0Selection = -2`.
 * 2. Calls `CGuiBasePanel::Update(fDeltaTime)`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` shrink-wraps `push edi` inside `m_bNeedsUpdate != 0` and tail-duplicates the `CGuiBasePanel::Update(fDeltaTime)` call + epilogue directly into the `m_nActiveTab == 0` branch.
 */

extern int g_nLastTab0Selection;
extern int g_nLastTab1Selection;

struct CGuiBasePanel {
    void Update(float fDeltaTime);
};

class CGuiDualPanel : public CGuiBasePanel {
public:
    unsigned char m_pad00[0xd4];
    int m_nActiveTab;
    unsigned char m_padD8[0x23c8];
    int m_bNeedsUpdate;

    int GetTab0Selection();
    int GetTab1Selection();
    void ApplyTab0Selection(int nSelection);
    void ApplyTab1Selection(int nSelection);
    void UpdatePanel(float fDeltaTime);
};

void CGuiDualPanel::UpdatePanel(float fDeltaTime) {
    if (m_bNeedsUpdate) {
        if (m_nActiveTab == 0) {
            m_bNeedsUpdate = 0;
            int nSel = GetTab0Selection();
            if (g_nLastTab0Selection != nSel) {
                ApplyTab0Selection(nSel);
                g_nLastTab0Selection = nSel;
            }
            g_nLastTab1Selection = -2;
        } else if (m_nActiveTab == 1) {
            m_bNeedsUpdate = 0;
            int nSel = GetTab1Selection();
            if (g_nLastTab1Selection != nSel) {
                ApplyTab1Selection(nSel);
                g_nLastTab1Selection = nSel;
            }
            g_nLastTab0Selection = -2;
        }
    }
    CGuiBasePanel::Update(fDeltaTime);
}
