// Function: je_crt_0057d890
// Address:  0x0057d890 (497 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:56:44.304Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057d890
/*
 * Notes:
 * CGuiHudStatusBars::UpdateBarWidths (0x0057d890, 497 B) recalculates and updates the on-screen pixel widths of the player's Health, Chi, and Focus HUD status bars based on the player character's current maximum stats, proportionally scaling all three bars down if the longest bar exceeds the 300-pixel HUD cap.
 * 
 * Parameters & Key Structures:
 * - this (ecx): CGuiHudStatusBars panel containing three embedded CGuiProgressBar widgets: m_HealthBar (+0xa84), m_ChiBar (+0xcb0), and m_FocusBar (+0x1108), each storing a 16-byte CRect m_rcRect (+0x04) and exposing virtual SetRect(const CRect&) at vtable +0x04.
 * - g_pApp (0x0076c924 -> +0xa0 m_pInternal -> GetPlayerCharacter 0x00424700): returns the player character object with virtual GetMaxHealth (+0xe0), virtual GetMaxChi (+0xe4), and float m_fMaxFocus (+0x488).
 * 
 * Algorithm & Side Effects:
 * 1. Computes raw bar widths: fHealthW = GetMaxHealth() * 0.2f + 20.0f, fChiW = GetMaxChi() * 0.2f + 20.0f, and fFocusW = (float)(int)(m_fMaxFocus * 0.2f) + 20.0f.
 * 2. Finds fMaxW = max(fHealthW, fChiW, fFocusW). If fMaxW > 300.0f, computes fScale = 300.0f / fMaxW and multiplies all three widths by fScale so their relative proportions remain intact.
 * 3. For each of the three bars, copies m_rcRect, overwrites rc.w with the truncated integer width, and invokes virtual SetRect(rc).
 * 
 * Compiler Codegen Notes:
 * Using (fMaxW <= fFocusW) reproduces fcom [esp+0x10]; fnstsw ax; test ah, 0x41; je directly on the x87 top-of-stack without reloading fFocusW, matching all 135 instructions and the 0x20-byte stack frame exactly.
 */

struct CRect {
    int x;
    int y;
    int w;
    int h;
};

struct CGuiProgressBar {
    virtual void VFunc00();
    virtual void SetRect(const CRect& rc);

    CRect m_rcRect;
};

struct CPlayerCharacter {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual int GetMaxHealth();
    virtual int GetMaxChi();

    unsigned char m_pad004[0x484];
    float m_fMaxFocus;
};

struct CClientExoAppInternal {
    CPlayerCharacter* GetPlayerCharacter();
};

struct CClientExoApp {
    unsigned char m_pad00[0xa0];
    CClientExoAppInternal* m_pInternal;
};

extern CClientExoApp* g_pApp;

struct CGuiHudStatusBars {
    unsigned char m_pad0000[0xa84];
    CGuiProgressBar m_HealthBar;
    unsigned char m_pad0a98[0xcb0 - 0xa98];
    CGuiProgressBar m_ChiBar;
    unsigned char m_pad0cc4[0x1108 - 0xcc4];
    CGuiProgressBar m_FocusBar;

    void UpdateBarWidths();
};

void CGuiHudStatusBars::UpdateBarWidths() {
    CPlayerCharacter* pPlayer = g_pApp->m_pInternal->GetPlayerCharacter();
    float fHealthW = (float)pPlayer->GetMaxHealth() * 0.2f + 20.0f;
    float fChiW = (float)pPlayer->GetMaxChi() * 0.2f + 20.0f;
    float fFocusW = (float)(int)(pPlayer->m_fMaxFocus * 0.2f) + 20.0f;

    float fMaxW = (fHealthW > fChiW) ? fHealthW : fChiW;
    fMaxW = (fMaxW > fFocusW) ? fMaxW : fFocusW;
    if (fMaxW > 300.0f) {
        float fScale = 300.0f / fMaxW;
        fHealthW *= fScale;
        fChiW *= fScale;
        fFocusW *= fScale;
    }

    CRect rc = m_HealthBar.m_rcRect;
    rc.w = (int)fHealthW;
    m_HealthBar.SetRect(rc);

    rc = m_ChiBar.m_rcRect;
    rc.w = (int)fChiW;
    m_ChiBar.SetRect(rc);

    rc = m_FocusBar.m_rcRect;
    rc.w = (int)fFocusW;
    m_FocusBar.SetRect(rc);
}
