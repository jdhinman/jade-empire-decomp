// Function: je_crt_00515630
// Address:  0x00515630 (470 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:40:37.451Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00515630
/*
 * Notes:
 * CGuiMinimap::SetDisplayMode (0x00515630, 470 B) transitions the HUD minimap between its three display modes (hidden, small, and expanded/large), clamps the target viewport to the maximum allowed bounds, animates both the frame and border widgets, and persists the selected mode into the application options object.
 * 
 * Parameters & Globals:
 * - this (ecx): CGuiMinimap instance with m_rcBounds (+0x04), m_fAlpha (+0x50), m_FrameControl (+0x80), m_rcMaxBounds (+0xd8), m_BorderControl (+0x318), and m_bDirty (+0xabc).
 * - nMode (int): 0 = hidden (g_rcMinimapHidden at 0x0075b4e8: -1,-1,1,1, duration 0.0f), 1 = small (g_rcMinimapSmall at 0x0075b4f8: 512,8,120,120, duration 0.0f), 2 = large (animates from g_rcMinimapSmall to g_rcMinimapLarge at 0x0075b508: 432,8,200,200 over 0.25f seconds).
 * - g_nMinimapMode (0x0076caf4): cached current mode, also mirrored to g_pApp->m_pOptions->m_nMinimapMode (0x0076c924 -> +0xb8 -> +0xd0).
 * 
 * Algorithm & Side Effects:
 * 1. Saves nMode to g_nMinimapMode, copies m_rcBounds into rcStart, and selects rcTarget and fDuration via switch(nMode).
 * 2. Copies m_rcMaxBounds to rcMax; if rcTarget.w > rcMax.w, shifts rcTarget.x right-aligned (rcTarget.x += rcTarget.w; rcTarget.w = rcMax.w; rcTarget.x -= rcTarget.w) and clamps rcTarget.h to rcMax.h.
 * 3. Insets rcDest by (+1, +1, -3, -3) and animates m_FrameControl (0x0052a300), fades out (0x00514980), animates the minimap panel rect by value (0x005147b0), and fades back in.
 * 4. Expands rcDest width/height by +2, resets rcDest origin to (-1, -1) and rcStart origin to (0, 0), animates m_BorderControl, sets m_fAlpha = 1.0f and m_bDirty = 1, and updates app options.
 * 
 * Compiler Codegen Notes:
 * Separating rcTarget.x += rcTarget.w; rcTarget.w = rcMax.w; rcTarget.x -= rcTarget.w; prevents MSVC 7.1 from folding (w - maxW), matching the exact add/mov/sub sequence and ecx/edx coloring across all 137 instructions with a 0x20-byte stack frame.
 */

struct CRect {
    int x;
    int y;
    int w;
    int h;
};

struct CGuiAnimControl {
    unsigned char m_pad00[0x10];

    void AnimateRect(const CRect& rcStart, const CRect& rcEnd, float fDuration, int nArg4, int nArg5);
};

struct CAppOptions {
    unsigned char m_pad00[0xd0];
    int m_nMinimapMode;
};

struct CClientExoApp {
    unsigned char m_pad00[0xb8];
    CAppOptions* m_pOptions;
};

extern int g_nMinimapMode;
extern CRect g_rcMinimapHidden;
extern CRect g_rcMinimapSmall;
extern CRect g_rcMinimapLarge;
extern CClientExoApp* g_pApp;

struct CGuiMinimap {
    unsigned char m_pad00[0x04];
    CRect m_rcBounds;
    unsigned char m_pad14[0x50 - 0x14];
    float m_fAlpha;
    unsigned char m_pad54[0x80 - 0x54];
    CGuiAnimControl m_FrameControl;
    unsigned char m_pad90[0xd8 - 0x90];
    CRect m_rcMaxBounds;
    unsigned char m_padE8[0x318 - 0xe8];
    CGuiAnimControl m_BorderControl;
    unsigned char m_pad328[0xabc - 0x328];
    int m_bDirty;

    void SetFade(int nMode, float fDuration);
    void AnimatePanelRect(CRect rcDest, float fDuration);
    void SetDisplayMode(int nMode);
};

void CGuiMinimap::SetDisplayMode(int nMode) {
    g_nMinimapMode = nMode;
    CRect rcStart = m_rcBounds;
    CRect rcTarget;
    rcTarget.h = 0;
    rcTarget.w = 0;
    rcTarget.y = 0;
    rcTarget.x = 0;
    float fDuration = 0.0f;

    switch (nMode) {
    case 0:
        rcTarget = g_rcMinimapHidden;
        fDuration = 0.0f;
        break;
    case 1:
        rcTarget = g_rcMinimapSmall;
        fDuration = 0.0f;
        break;
    case 2:
        rcStart = g_rcMinimapSmall;
        rcTarget = g_rcMinimapLarge;
        fDuration = 0.25f;
        break;
    }

    CRect rcMax = m_rcMaxBounds;
    if (rcTarget.w > rcMax.w) {
        rcTarget.x += rcTarget.w;
        rcTarget.w = rcMax.w;
        rcTarget.x -= rcTarget.w;
    }
    if (rcTarget.h > rcMax.h) {
        rcTarget.h = rcMax.h;
    }

    CRect rcDest = rcTarget;
    rcDest.y += 1;
    rcDest.h -= 3;
    rcDest.x += 1;
    rcDest.w -= 3;
    m_FrameControl.AnimateRect(rcStart, rcDest, fDuration, 0, 0);

    SetFade(0, 0.0f);
    AnimatePanelRect(rcDest, fDuration);
    SetFade(1, fDuration);

    rcDest.w += 2;
    rcDest.h += 2;
    rcDest.y = -1;
    rcDest.x = -1;
    rcStart.x = 0;
    rcStart.y = 0;
    m_BorderControl.AnimateRect(rcStart, rcDest, fDuration, 0, 0);

    m_fAlpha = 1.0f;
    m_bDirty = 1;
    g_pApp->m_pOptions->m_nMinimapMode = g_nMinimapMode;
}
