// Function: je_crt_00557080
// Address:  0x00557080 (156 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:06:28.516Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00557080
/*
 * Notes:
 * Subsystem: GUI Timed Screen Update & Overlay Fade (`CGuiTimedScreen`, `CGuiBaseScreen`, `CGuiFadeWidget`).
 * 
 * Role: `CGuiTimedScreen::UpdateScreen(float fDeltaTime)` (`__thiscall`, 1 stack parameter) decrements an active countdown timer on each frame; when the timer reaches zero, it triggers the timeout selection handler and queues a two-stage alpha fade animation on the screen overlay before delegating to `CGuiBaseScreen::Update`.
 * 
 * Parameters & Key Struct Offsets (`CGuiTimedScreen`):
 * - `this` (`ecx`, preserved in `esi`): Timed screen instance.
 *   - `+0xd4`: `CGuiListWidget m_List` (`GetSelectedIndex()` at `0x521c00`).
 *   - `+0x1570`: `CGuiFadeWidget m_Overlay` (`AnimateAlpha(...)` at `0x52a640`, cached in `edi`).
 *   - `+0x2ad8`: `float m_fCountdown` — remaining countdown time in seconds (`<= 0.0f` means inactive).
 * - `fDeltaTime` (`[esp+0x8]`): Frame elapsed time in seconds.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_fCountdown > 0.0f` (`fld; fcomp 0.0f; test ah, 0x41; jne`).
 * 2. If positive, subtracts `fDeltaTime` (`m_fCountdown -= fDeltaTime`) and checks `m_fCountdown <= 0.0f` (`fst; fcomp 0.0f; test ah, 0x41; jp`):
 *    - Resets `m_fCountdown = 0.0f`.
 *    - Fetches `nSelected = m_List.GetSelectedIndex()` and invokes `OnSelectionTimeout(nSelected, 0)` (`0x556ec0`).
 *    - Calls `m_Overlay.AnimateAlpha(0.0f, 0.0f, 1.0f, 0.0f, 0, 1)` to hide immediately, followed by `m_Overlay.AnimateAlpha(0.0f, 1.0f, 0.05f, 0.4f, 0, 1)` to fade back in after a `0.4f` delay.
 * 3. Calls `CGuiBaseScreen::Update(fDeltaTime)` (`0x51b920`).
 * 
 * Compiler Codegen Notes:
 * Storing `int nSelected = m_List.GetSelectedIndex()` in a local before `OnSelectionTimeout(nSelected, 0)` prevents MSVC 7.1 `/O2` from hoisting `push 0` above `m_fCountdown = 0.0f`, while shrink-wrapped `push edi` preserves `&m_Overlay` across the two `AnimateAlpha` calls.
 */

struct CGuiListWidget {
    int m_nDummy;
    int GetSelectedIndex();
};

struct CGuiFadeWidget {
    int m_nDummy;
    void AnimateAlpha(float fStart, float fEnd, float fDuration, float fDelay, int nCurve, int bReset);
};

struct CGuiBaseScreen {
    void Update(float fDeltaTime);
};

class CGuiTimedScreen : public CGuiBaseScreen {
public:
    unsigned char m_pad00[0xd4];
    CGuiListWidget m_List;
    unsigned char m_padD8[0x1498];
    CGuiFadeWidget m_Overlay;
    unsigned char m_pad1574[0x1564];
    float m_fCountdown;

    void OnSelectionTimeout(int nIndex, int bImmediate);
    void UpdateScreen(float fDeltaTime);
};

void CGuiTimedScreen::UpdateScreen(float fDeltaTime) {
    if (m_fCountdown > 0.0f) {
        m_fCountdown -= fDeltaTime;
        if (m_fCountdown <= 0.0f) {
            m_fCountdown = 0.0f;
            int nSelected = m_List.GetSelectedIndex();
            OnSelectionTimeout(nSelected, 0);
            m_Overlay.AnimateAlpha(0.0f, 0.0f, 1.0f, 0.0f, 0, 1);
            m_Overlay.AnimateAlpha(0.0f, 1.0f, 0.05f, 0.4f, 0, 1);
        }
    }
    CGuiBaseScreen::Update(fDeltaTime);
}
