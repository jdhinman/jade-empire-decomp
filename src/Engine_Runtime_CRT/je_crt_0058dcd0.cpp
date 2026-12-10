// Function: je_crt_0058dcd0
// Address:  0x0058dcd0 (246 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:21:36.934Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058dcd0
/*
 * Notes:
 * Subsystem & Role:
 * `CGuiOverlayPanel::SaveAndHideWidgets` (0x0058dcd0, 246 bytes) is a `__thiscall` UI state-preservation method in `Engine_Runtime_CRT.cpp` / GUI panel subsystem. It hides the panel's primary widget, snapshots the current visibility flags of all dynamic child widgets into a parallel integer array before hiding each of them, and snapshots and hides an auxiliary widget.
 * 
 * Parameters & Key Struct Offsets (`CGuiOverlayPanel`):
 * - `this` (`ECX` -> `EDI`): `CGuiOverlayPanel*`:
 *   - `+0x8a4` (`m_aWidgets`): `CExoArrayList<CGuiWidget>` (`+0x8a4` `m_nNumElements`, `+0x8a8` `m_nArraySize`, `+0x8ac` `m_pElements`; element stride `0x1f0`, `m_bVisible` bit 1 at `+0x38`).
 *   - `+0x8b0` (`m_aSavedVisibility`): `CExoArrayList<int32_t>` (`+0x8b0` `m_nNumElements`, `+0x8b4` `m_nArraySize`, `+0x8b8` `m_pElements`; resized via `SetSize` at `0x00457e20`).
 *   - `+0xab8` (`m_cMainWidget`): Embedded `CGuiWidget` (`m_bVisible` flags dword at `+0xaf0`).
 *   - `+0x16e8` (`m_cExtraWidget`): Embedded `CGuiWidget` (`m_bVisible` flags dword at `+0x1720`).
 *   - `+0x18d8` (`m_bSavedExtraVisible`, `int32_t`): Saved visibility bit for `m_cExtraWidget`.
 * - `nUnused` (`int32_t`, `[esp+0x4]`, `ret 0x4`): Unused parameter preserved in the method signature.
 * - `g_pExoBase` (0x0076c588): `+0x08` `m_pDebug` (`Assert(0x72b, "../commoninclude\\exobase.h", 0)` at `0x006531f0`).
 * 
 * Algorithm & Side Effects:
 * 1. Clears `m_cMainWidget.m_bVisible` (bit 1 at `+0xaf0`).
 * 2. Reads `nCount = m_aWidgets.m_nNumElements` and resizes `m_aSavedVisibility` to `nCount` via `SetSize(nCount)`.
 * 3. For `i = 0 .. nCount - 1`, copies `m_aWidgets[i].IsVisible()` into `m_aSavedVisibility[i]` and calls `m_aWidgets[i].SetVisible(0)` (each `operator[]` performing bounds-check asserts against `../commoninclude\exobase.h` line `0x72b`).
 * 4. Saves `m_cExtraWidget.IsVisible()` into `m_bSavedExtraVisible` and clears `m_cExtraWidget.m_bVisible`.
 * 
 * Edge Cases & Compiler Codegen Details:
 * - When `m_aWidgets.m_nNumElements <= 0`, the loop is skipped after `SetSize(nCount)` and `m_cExtraWidget` is still snapshotted and hidden.
 * - Using trivial inline `SetVisible(int32_t)` and `IsVisible()` methods on `CGuiWidget` prevents MSVC 7.1 `/O2` from CSE-merging the read and clear on `m_cExtraWidget` and reproduces the exact `add eax, ebx` address computation inside the loop (`69/69` instructions, `stack_delta = 0`).
 */

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t    m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CGuiWidget {
    uint8_t  m_pad00[0x38];
    uint32_t m_bFlag0 : 1;
    uint32_t m_bVisible : 1;
    uint8_t  m_pad3c[0x1b4];

    void SetVisible(int32_t bVis) { m_bVisible = bVis; }
    int32_t IsVisible() const { return m_bVisible; }
};

struct CGuiWidgetArray {
    int32_t     m_nNumElements;
    int32_t     m_nArraySize;
    CGuiWidget* m_pElements;

    CGuiWidget& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CIntArray {
    int32_t  m_nNumElements;
    int32_t  m_nArraySize;
    int32_t* m_pElements;

    void SetSize(int32_t nSize);

    int32_t& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGuiOverlayPanel {
public:
    uint8_t         m_pad00[0x8a4];
    CGuiWidgetArray m_aWidgets;
    CIntArray       m_aSavedVisibility;
    uint8_t         m_pad8bc[0x1fc];
    CGuiWidget      m_cMainWidget;
    uint8_t         m_padCa8[0xa40];
    CGuiWidget      m_cExtraWidget;
    int32_t         m_bSavedExtraVisible;

    void SaveAndHideWidgets(int32_t nUnused);
};

void CGuiOverlayPanel::SaveAndHideWidgets(int32_t nUnused) {
    m_cMainWidget.SetVisible(0);

    int32_t nCount = m_aWidgets.m_nNumElements;
    m_aSavedVisibility.SetSize(nCount);

    for (int32_t i = 0; i < nCount; ++i) {
        m_aSavedVisibility[i] = m_aWidgets[i].IsVisible();
        m_aWidgets[i].SetVisible(0);
    }

    m_bSavedExtraVisible = m_cExtraWidget.IsVisible();
    m_cExtraWidget.SetVisible(0);
}
