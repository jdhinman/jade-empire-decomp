// Function: je_ui_00534790
// Address:  0x00534790 (1026 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:18:39.246Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534790
/*
 * Notes:
 * Purpose: CGuiCharMenu::sub_00534790 refreshes 15 numeric text controls on the Jade Empire character/status UI menu from the active player creature. It retrieves the player pointer via g_pAppManager->m_pClientApp->GetPlayerCreature() (g_pAppManager at global pointer, m_pClientApp at +0xa0), converts each stat to a temporary 12-byte string object, and assigns it to each CUIControl (stride 0x1f0) via SetText.
 * 
 * Struct offsets: CPlayerCreature has virtual methods at vtable +0xe0 (health), +0xe4 (chi), +0x148 (charm), +0x14c (intimidation), and +0x150 (intuition); fields at +0x488 (volatile float focus), +0x93c (int body), +0x940 (int spirit), and +0x944 (int mind). CGuiCharMenu contains 15 consecutive 0x1f0-byte CUIControl members from +0x5b9c through +0x76bc, updated in display-group order (Body/Mind/Spirit clamped >= 1, Health/Chi/Focus clamped >= 0, six secondary attribute displays clamped >= 1, then Charm/Intuition/Intimidation unclamped).
 * 
 * ABI & codegen rationale: Standard __thiscall (this in ECX, 0 stack args) under /EHsc with a 0x20-byte local frame and SEH state transitions 0x0..0xe resetting to -1 via cached EBX. MSVC .NET 2003 reuses temporary slot [esp+0x14] for the first 14 temporaries and places the 15th at [esp+0x20]. Declaring m_fFocus as volatile float prevents CSE across the ternary clamp, reproducing MSVC's dual inline x87 truncation sequences (fnstcw/or ah,0xc/fldcw/fistp/fldcw) at [esp+0xe] and [esp+0x10] rather than collapsing to __ftol2.
 * 
 * Edge cases: Assumes g_pAppManager, m_pClientApp, and the returned player pointer are non-null. Because the clamp expressions evaluate the virtual getters (+0xe0, +0xe4) and volatile float twice when non-negative, hooks on those getters must remain side-effect free.
 */

#include "je_common.h"

struct CFormattedText {
    int m_nField0;
    int m_nField4;
    int m_nField8;
    CFormattedText(int nValue);
    ~CFormattedText();
};

struct CUIControl {
    uint8_t m_pad[0x1f0];
    void SetText(const CFormattedText& sText);
};

struct CPlayerCreature {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8(); virtual void vcc();
    virtual void vd0(); virtual void vd4(); virtual void vd8(); virtual void vdc();
    virtual int GetHealth();
    virtual int GetChi();
    virtual void ve8(); virtual void vec();
    virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfc();
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10c();
    virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c();
    virtual void v130(); virtual void v134(); virtual void v138(); virtual void v13c();
    virtual void v140(); virtual void v144();
    virtual int GetCharm();
    virtual int GetIntimidation();
    virtual int GetIntuition();

    uint8_t m_pad0[0x484];
    volatile float m_fFocus;
    uint8_t m_pad1[0x4b0];
    int m_nBody;
    int m_nSpirit;
    int m_nMind;
};

struct CClientApp {
    CPlayerCreature* GetPlayerCreature();
};

struct CAppManager {
    uint8_t m_pad[0xa0];
    CClientApp* m_pClientApp;
};

extern CAppManager* g_pAppManager;

struct CGuiCharMenu {
    uint8_t m_pad[0x5b9c];
    CUIControl m_ctlBody;
    CUIControl m_ctlHealth;
    CUIControl m_ctlMind;
    CUIControl m_ctlChi;
    CUIControl m_ctlSpirit;
    CUIControl m_ctlFocus;
    CUIControl m_ctlDerivedBodyA;
    CUIControl m_ctlDerivedSpiritA;
    CUIControl m_ctlDerivedMindA;
    CUIControl m_ctlDerivedSpiritB;
    CUIControl m_ctlDerivedMindB;
    CUIControl m_ctlDerivedBodyB;
    CUIControl m_ctlCharm;
    CUIControl m_ctlIntuition;
    CUIControl m_ctlIntimidation;

    void sub_00534790();
};

void CGuiCharMenu::sub_00534790() {
    CPlayerCreature* pPlayer = g_pAppManager->m_pClientApp->GetPlayerCreature();
    m_ctlBody.SetText(CFormattedText(pPlayer->m_nBody < 1 ? 1 : pPlayer->m_nBody));
    m_ctlMind.SetText(CFormattedText(pPlayer->m_nMind < 1 ? 1 : pPlayer->m_nMind));
    m_ctlSpirit.SetText(CFormattedText(pPlayer->m_nSpirit < 1 ? 1 : pPlayer->m_nSpirit));
    m_ctlHealth.SetText(CFormattedText(pPlayer->GetHealth() < 0 ? 0 : pPlayer->GetHealth()));
    m_ctlChi.SetText(CFormattedText(pPlayer->GetChi() < 0 ? 0 : pPlayer->GetChi()));
    m_ctlFocus.SetText(CFormattedText((int)pPlayer->m_fFocus < 0 ? 0 : (int)pPlayer->m_fFocus));
    m_ctlDerivedBodyA.SetText(CFormattedText(pPlayer->m_nBody < 1 ? 1 : pPlayer->m_nBody));
    m_ctlDerivedSpiritA.SetText(CFormattedText(pPlayer->m_nSpirit < 1 ? 1 : pPlayer->m_nSpirit));
    m_ctlDerivedMindA.SetText(CFormattedText(pPlayer->m_nMind < 1 ? 1 : pPlayer->m_nMind));
    m_ctlDerivedSpiritB.SetText(CFormattedText(pPlayer->m_nSpirit < 1 ? 1 : pPlayer->m_nSpirit));
    m_ctlDerivedMindB.SetText(CFormattedText(pPlayer->m_nMind < 1 ? 1 : pPlayer->m_nMind));
    m_ctlDerivedBodyB.SetText(CFormattedText(pPlayer->m_nBody < 1 ? 1 : pPlayer->m_nBody));
    m_ctlCharm.SetText(CFormattedText(pPlayer->GetCharm()));
    m_ctlIntuition.SetText(CFormattedText(pPlayer->GetIntuition()));
    m_ctlIntimidation.SetText(CFormattedText(pPlayer->GetIntimidation()));
}
