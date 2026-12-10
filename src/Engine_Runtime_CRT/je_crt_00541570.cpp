// Function: je_crt_00541570
// Address:  0x00541570 (372 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:11:52.485Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00541570
/*
 * Notes:
 * CCombatHudPanel::HighlightStyleSlot updates the active highlight state and alpha across five 496-byte (0x1f0) SHudStyleBar widgets starting at offset +0x504 (bitfield m_bActive at +0x00 bit 1, float m_fAlpha at +0xc4) and forwards non-negative style indices to SelectStyleById. It first retrieves the primary player via g_pAppManager->m_pServerExoApp->GetPrimaryPlayer(), returning early if null. When g_bShowStyleBarHighlights is non-zero, it initializes five active flags and five alpha floats to zero and executes a 4-case jump-table switch on nSlot (cases 0..3 activate bars 1..4 respectively with m_fHighlightAlpha at +0x18ec, while default activates bar 0), then writes all five alphas and bitfield flags. Finally, if nSlot >= 0, it looks up pPlayer->m_anStyleIds[nSlot] (+0x810) and calls SelectStyleById.
 */

extern int g_bShowStyleBarHighlights;

struct CPlayerCreature {
    unsigned int m_pad00[516];
    int m_anStyleIds[8];
};

struct CServerExoApp {
    CPlayerCreature* GetPrimaryPlayer();
};

struct CAppManager {
    unsigned int m_pad00[40];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

struct SHudStyleBar {
    unsigned int m_bBit0 : 1;
    unsigned int m_bActive : 1;
    unsigned int m_pad04[48];
    float m_fAlpha;
    unsigned int m_padC8[74];

    void SetActive(int bActive) { m_bActive = bActive; }
    void SetAlpha(float fAlpha) { m_fAlpha = fAlpha; }
};

struct CCombatHudPanel {
    unsigned int m_pad00[321];
    SHudStyleBar m_aStyleBars[5];
    unsigned int m_padEB4[654];
    float m_fHighlightAlpha;

    void SelectStyleById(int nStyleId);
    void HighlightStyleSlot(int nSlot);
};

void CCombatHudPanel::HighlightStyleSlot(int nSlot) {
    CPlayerCreature* pPlayer = g_pAppManager->m_pServerExoApp->GetPrimaryPlayer();
    if (pPlayer == 0) {
        return;
    }
    if (g_bShowStyleBarHighlights != 0) {
        float fAlpha4 = 0.0f;
        int bActive0 = 0;
        float fAlpha1 = 0.0f;
        float fAlpha2 = 0.0f;
        float fAlpha3 = 0.0f;
        float fAlpha0 = 0.0f;
        int bActive1 = 0;
        int bActive2 = 0;
        int bActive3 = 0;
        int bActive4 = 0;
        switch (nSlot) {
            case 0:
                bActive1 = 1;
                fAlpha1 = m_fHighlightAlpha;
                break;
            case 2:
                bActive3 = 1;
                fAlpha3 = m_fHighlightAlpha;
                break;
            case 1:
                bActive2 = 1;
                fAlpha2 = m_fHighlightAlpha;
                break;
            case 3:
                bActive4 = 1;
                fAlpha4 = m_fHighlightAlpha;
                break;
            default:
                bActive0 = 1;
                fAlpha0 = m_fHighlightAlpha;
                break;
        }
        m_aStyleBars[0].SetAlpha(fAlpha0);
        m_aStyleBars[1].SetAlpha(fAlpha1);
        m_aStyleBars[2].SetAlpha(fAlpha2);
        m_aStyleBars[3].SetAlpha(fAlpha3);
        m_aStyleBars[4].SetAlpha(fAlpha4);
        m_aStyleBars[0].SetActive(bActive0);
        m_aStyleBars[1].SetActive(bActive1);
        m_aStyleBars[2].SetActive(bActive2);
        m_aStyleBars[3].SetActive(bActive3);
        m_aStyleBars[4].SetActive(bActive4);
    }
    if (nSlot >= 0) {
        SelectStyleById(pPlayer->m_anStyleIds[nSlot]);
    }
}
