// Function: je_crt_00540f70
// Address:  0x00540f70 (441 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:43:57.780Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00540f70
/*
 * Notes:
 * Updates the HUD combat-style notification banner (`CGuiStyleBanner::UpdateStyleBanner`, `__thiscall`, 1 arg `int nStyleId`).
 * 
 * Algorithm & struct offsets:
 * - Clears `m_labelText` (`this+0x28c`, `SetText` at `0x529280`) using an implicit empty `CExoString("")` temporary (SEH state `0`).
 * - If `nStyleId == -1`, queues a fade-out on `m_fader` (`this+0x128`, `0x52a640`) from `m_fCurrentAlpha` (`this+0x1d0`) to `0.0f` (step `0.05f`, duration `0.25f`, delay `0.0f`, append `0`) and returns.
 * - Compares `nStyleId != m_nCurrentStyleId` (`this+0x1844`) into `bStyleChanged`, then fetches the player creature via `g_pGameApp->m_pServer->GetPlayerCreature()` (`g_pGameApp+0xa0`, `0x424700`). If null, saves `m_nPendingStyleId = nStyleId` (`this+0x1830`) and returns.
 * - Looks up `nStyleIdx = pPlayer->FindStyleIndex(nStyleId)` (`0x4eb690`); if `>= 0`, retrieves `CStyleInfo*` from `pPlayer->m_aStyles.GetAt(nStyleIdx)` (`pPlayer+0x464`, `0x40a8e0`) and sets the label's StrRef to `pStyle->m_nNameStrRef` (`+0x78`, `0x5292f0`).
 * - Copies `m_panel.m_rect` (`this+0xd8`, 16 bytes), computes `nBottom = rc.h + rc.y`, queries `m_paddingMetric.GetPadding() >> 1` (`this+0x1c4`, `0x526c10`) and `m_textMetric.GetTextHeight(-1)` (`this+0x230`, `0x5277c0`), updates `rc.h` and `rc.y = nBottom - nNewHeight`, and calls `m_panel.SetRect(&rc)` (`this+0xd4`, vtable `+0x04`).
 * - If `bStyleChanged`, queues a `0.15s` fade-in to `1.0f` followed by an appended `5.0s`-delayed `0.25s` fade-out to `0.0f`.
 */

#include <stddef.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString(const char* pszText);
    ~CExoString();
};

struct SGuiRect {
    int x;
    int y;
    int w;
    int h;
};

class CGuiPanelElement {
public:
    SGuiRect m_rect;

    virtual void Dummy0();
    virtual void SetRect(const SGuiRect* pRect);
};

class CGuiFader {
public:
    void QueueFade(float fFromAlpha, float fToAlpha, float fStep, float fDuration, float fDelay, int bAppend);
};

class CGuiPaddingMetric {
public:
    int GetPadding();
};

class CGuiTextMetric {
public:
    int GetTextHeight(int nMaxWidth);
};

class CGuiLabelText {
public:
    void SetText(const CExoString& sText);
    void SetStrRef(int nStrRef);
};

struct CStyleInfo {
    unsigned char m_pad00[0x78];
    int m_nNameStrRef;
};

class CStyleArray {
public:
    CStyleInfo*& GetAt(int nIndex);
};

class CCreature {
public:
    unsigned char m_pad00[0x464];
    CStyleArray m_aStyles;

    int FindStyleIndex(int nStyleId);
};

class CServerExoApp {
public:
    CCreature* GetPlayerCreature();
};

class CGameApp {
public:
    unsigned char m_pad00[0xa0];
    CServerExoApp* m_pServer;
};

extern CGameApp* g_pGameApp;

class CGuiStyleBanner {
public:
    unsigned char m_pad00[0xd4];            // +0x000
    CGuiPanelElement m_panel;               // +0x0d4 (vptr +0xd4, rect +0xd8..+0xe7)
    unsigned char m_padE8[0x40];            // +0x0e8
    CGuiFader m_fader;                      // +0x128
    unsigned char m_pad129[0x9b];           // +0x129
    CGuiPaddingMetric m_paddingMetric;      // +0x1c4
    unsigned char m_pad1c5[0x0b];           // +0x1c5
    float m_fCurrentAlpha;                  // +0x1d0
    unsigned char m_pad1d4[0x5c];           // +0x1d4
    CGuiTextMetric m_textMetric;            // +0x230
    unsigned char m_pad231[0x5b];           // +0x231
    CGuiLabelText m_labelText;              // +0x28c
    unsigned char m_pad28d[0x15a3];         // +0x28d
    int m_nPendingStyleId;                  // +0x1830
    unsigned char m_pad1834[0x10];          // +0x1834
    int m_nCurrentStyleId;                  // +0x1844

    void UpdateStyleBanner(int nStyleId);
};

void CGuiStyleBanner::UpdateStyleBanner(int nStyleId) {
    m_labelText.SetText("");
    if (nStyleId == -1) {
        m_fader.QueueFade(m_fCurrentAlpha, 0.0f, 0.05f, 0.25f, 0.0f, 0);
        return;
    }

    int bStyleChanged = (nStyleId != m_nCurrentStyleId);
    CCreature* pPlayer = g_pGameApp->m_pServer->GetPlayerCreature();
    if (!pPlayer) {
        m_nPendingStyleId = nStyleId;
        return;
    }

    int nStyleIdx = pPlayer->FindStyleIndex(nStyleId);
    if (nStyleIdx >= 0) {
        CStyleInfo* pStyle = pPlayer->m_aStyles.GetAt(nStyleIdx);
        m_labelText.SetStrRef(pStyle->m_nNameStrRef);
    }

    SGuiRect rc = m_panel.m_rect;
    int nBottom = rc.h + rc.y;
    int nHalfPad = m_paddingMetric.GetPadding() >> 1;
    int nNewHeight = m_textMetric.GetTextHeight(-1) + nHalfPad;
    rc.h = nNewHeight;
    rc.y = nBottom - nNewHeight;
    m_panel.SetRect(&rc);

    if (bStyleChanged) {
        m_fader.QueueFade(m_fCurrentAlpha, 1.0f, 0.05f, 0.15f, 0.0f, 0);
        m_fader.QueueFade(1.0f, 0.0f, 0.05f, 0.25f, 5.0f, 1);
    }
}
