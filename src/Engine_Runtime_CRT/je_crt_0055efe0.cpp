// Function: je_crt_0055efe0
// Address:  0x0055efe0 (426 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:06:12.118Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055efe0
/*
 * Notes:
 * Subsystem: GUI HUD Target/Overlay Layout Synchronization (`CGuiHudPanel::UpdateOverlayLayout`, Engine_Runtime_CRT.cpp).
 * Role: Synchronizes the shared floating HUD overlay (`CGuiHudOverlay`) with this HUD panel when this panel is its active owner — updating the overlay's screen bounds, localized title string, two child progress/status bars (`m_bar1` at `+0x550`, `m_bar2` at `+0x740`, setting bar2's range to `0xcd` and value to `0xe6 - pPlayer->m_nStyleValue`), and conditionally revealing the extra indicator control (`+0x360`) based on active player state flags.
 * 
 * Parameters & Key Struct Offsets (`CGuiHudPanel*` in `ecx`):
 * - `+0x28`: `CGuiOwner* m_pOwner` (vtable `+0x00` = `GetGuiManager()`, `+0x8c` = `CGuiRootPanel*`, `+0x17c` = `CGuiHudOverlay*`).
 * - `+0x2bb4`: `CExoRect m_rectExtra`, `+0x2da4`: `CExoRect m_rectOuter`, `+0x2ed0`: `CExoLocString m_locTitle` (`GetString` at `0x654ea0`).
 * - `+0x3ad8`: `unsigned int m_nExtraFlags` (bit 1 set when extra control is displayed).
 * - `+0x3d68`: `CExoRect m_rectBar1`, `+0x3f58`: `CExoRect m_rectBar2`.
 * - `CGuiHudOverlay`: `+0x04`/`+0x08` = screen origin `(m_nX, m_nY)` subtracted from child screen rects to convert into overlay-local coordinates; `+0x360`, `+0x550`, `+0x740` = embedded `CGuiControl` children (`+0x38` = visibility flags, bit 1 set).
 * - `CGameCreature` (`g_pGameEngine->m_pWorld->GetActivePlayer()` at `0x424700`): `+0x4e8` = style/meter value, `+0x588`, `+0x958`, `+0x1230`, and `IsFlagA()` (`0x4e68e0`).
 * 
 * Algorithm & Modding Hooks:
 * Exits immediately if `pOverlay->GetOwner() != this` (`0x56e2f0`). Copies `m_rectOuter` and updates `pOverlay->SetRect` (`vtable +0x04`) and `pOverlay->SetTitle` (`0x56dab0`, constructing a 12-byte `CExoString` via `0x6534b0`). Converts `m_rectBar1` and `m_rectBar2` into overlay-local coordinates, shows both controls (`m_nFlags |= 2`), and sets `m_bar2` range (`0x51f5b0`, `205`) and value (`0x51f5e0`, `230 - m_nStyleValue`). Evaluates `(m_bSuppress == 0) & ((IsFlagA() || m_nFlagB != 0) & (m_nFlagC == 0))`; when true, enables `m_nExtraFlags |= 2` and positions/shows `m_extraControl`.
 */

struct CExoRect {
    int x;
    int y;
    int w;
    int h;
};

struct CExoString12 {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nExtra;
    CExoString12(const char* sText);
    ~CExoString12();
};

struct CExoLocString {
    const char* GetString();
};

class CGuiControl {
public:
    virtual void V00();
    virtual void SetRect(const CExoRect& rRect); // +0x04

    unsigned char m_pad04[0x34];
    unsigned int m_nFlags;            // +0x38
    unsigned char m_pad3c[0x1b4];     // total size 0x1f0

    void SetRange(int nMax);
    void SetValue(int nValue);
};

class CGuiHudOverlay {
public:
    virtual void V00();
    virtual void SetRect(const CExoRect& rRect); // +0x04

    int m_nX;                         // +0x04
    int m_nY;                         // +0x08
    unsigned char m_pad0c[0x354];
    CGuiControl m_extraControl;       // +0x360
    CGuiControl m_bar1;               // +0x550
    CGuiControl m_bar2;               // +0x740

    void* GetOwner();
    void SetTitle(CExoString12 sTitle);
};

class CGuiRootPanel {
public:
    unsigned char m_pad00[0x17c];
    CGuiHudOverlay* m_pOverlay;       // +0x17c
};

class CGuiManager {
public:
    unsigned char m_pad00[0x8c];
    CGuiRootPanel* m_pRootPanel;      // +0x8c
};

class CGuiOwner {
public:
    virtual CGuiManager* GetGuiManager(); // +0x00
};

class CGameCreature {
public:
    unsigned char m_pad00[0x4e8];
    int m_nStyleValue;                // +0x4e8
    unsigned char m_pad4ec[0x9c];
    int m_bSuppress;                  // +0x588
    unsigned char m_pad58c[0x3cc];
    int m_nFlagB;                     // +0x958
    unsigned char m_pad95c[0x8d4];
    int m_nFlagC;                     // +0x1230

    int IsFlagA();
};

class CWorldManager {
public:
    CGameCreature* GetActivePlayer();
};

class CGameEngine {
public:
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorld;          // +0xa0
};

extern CGameEngine* g_pGameEngine;

class CGuiHudPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiOwner* m_pOwner;              // +0x28
    unsigned char m_pad2c[0x2b88];
    CExoRect m_rectExtra;             // +0x2bb4
    unsigned char m_pad2bc4[0x1e0];
    CExoRect m_rectOuter;             // +0x2da4
    unsigned char m_pad2db4[0x11c];
    CExoLocString m_locTitle;         // +0x2ed0
    unsigned char m_pad2ed1[0xc07];
    unsigned int m_nExtraFlags;       // +0x3ad8
    unsigned char m_pad3adc[0x28c];
    CExoRect m_rectBar1;              // +0x3d68
    unsigned char m_pad3d78[0x1e0];
    CExoRect m_rectBar2;              // +0x3f58

    void UpdateOverlayLayout();
};

static __forceinline void SetScreenRect(CGuiControl* pChild, CExoRect r, int ox, int oy) {
    r.x -= ox;
    r.y -= oy;
    pChild->SetRect(r);
    pChild->m_nFlags |= 2;
}

void CGuiHudPanel::UpdateOverlayLayout() {
    CGuiHudOverlay* pOverlay = m_pOwner->GetGuiManager()->m_pRootPanel->m_pOverlay;
    if (pOverlay->GetOwner() != this) {
        return;
    }

    pOverlay->SetRect(CExoRect(m_rectOuter));
    pOverlay->SetTitle(m_locTitle.GetString());

    CGameCreature* pPlayer = g_pGameEngine->m_pWorld->GetActivePlayer();

    SetScreenRect(&pOverlay->m_bar1, m_rectBar1, pOverlay->m_nX, pOverlay->m_nY);
    SetScreenRect(&pOverlay->m_bar2, m_rectBar2, pOverlay->m_nX, pOverlay->m_nY);
    pOverlay->m_bar2.SetRange(0xcd);
    pOverlay->m_bar2.SetValue(0xe6 - pPlayer->m_nStyleValue);

    int bCanShow = (pPlayer->m_bSuppress == 0);
    int bHasMode = (pPlayer->IsFlagA() || pPlayer->m_nFlagB != 0);
    int bNotBlocked = (pPlayer->m_nFlagC == 0);
    if (bCanShow & (bHasMode & bNotBlocked)) {
        m_nExtraFlags |= 2;
        CExoRect rExtra = m_rectExtra;
        rExtra.x -= pOverlay->m_nX;
        rExtra.y -= pOverlay->m_nY;
        CGuiControl* pExtra = &pOverlay->m_extraControl;
        pExtra->SetRect(rExtra);
        pExtra->m_nFlags |= 2;
    }
}
