// Function: je_crt_0053db80
// Address:  0x0053db80 (157 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:20:12.937Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053db80
/*
 * Notes:
 * CCharGenMainPanel::OnButtonClicked (0x0053db80, 157 bytes, __thiscall, 2 stack args, ret 0x8) handles the character-generation customization trigger event in the Aurora GUI subsystem, opening and initializing the custom stats panel (ID 0x60).
 * 
 * Parameters & object layout:
 * - nUnused: first stack argument (4 bytes, unused in this handler).
 * - pSource: second stack argument (const void* / trigger identifier), compared against sentinel value 1 or the global alternate trigger tag (&g_nAlternateTrigger).
 * - CCharGenMainPanel: m_pHost (CGuiHost*) at +0x28, m_pStats (SCharGenStats*) at +0x40D0.
 * - SCharGenStats (0x14 bytes): m_nBody (+0x00), m_nSpirit (+0x04), m_nMind (+0x08), m_nStyle1 (+0x0C), and m_nStyle2 (+0x10).
 * - Global guard g_nDemoBuildMode: when equal to 1, disables opening the custom stats panel.
 * 
 * Algorithm & side effects:
 * 1. Returns immediately unless pSource matches sentinel 1 or &g_nAlternateTrigger and g_nDemoBuildMode != 1.
 * 2. Calls m_pHost->GetGuiManager()->CreatePanel(0x60, 0) to instantiate the character-generation stats panel.
 * 3. If m_pStats is already allocated, resets its five integer fields to {0, 0, 0, -1, -1}; otherwise allocates a new 20-byte SCharGenStats via operator new and initializes the same defaults, storing the result (or NULL on allocation failure) in m_pStats.
 * 4. Fetches panel 0x60 via m_pHost->GetGuiManager()->GetPanel(0x60) and passes m_pStats to CCharGenStatsPanel::SetStats.
 * 
 * Compiler codegen:
 * - MSVC 7.1 caches zero in EDI across CreatePanel, both SCharGenStats initialization branches, and null checks, using `or ecx, -1` to materialize -1 for the two style indices.
 * - Chaining CreatePanel pushes arguments before the virtual call to GetGuiManager, whereas storing GetGuiManager into a local before GetPanel(0x60) emits the virtual call first.
 */

#include "je_common.h"

struct SCharGenStats {
    int m_nBody;
    int m_nSpirit;
    int m_nMind;
    int m_nStyle1;
    int m_nStyle2;

    SCharGenStats() {
        m_nBody = 0;
        m_nSpirit = 0;
        m_nMind = 0;
        m_nStyle1 = -1;
        m_nStyle2 = -1;
    }

    void Reset() {
        m_nBody = 0;
        m_nSpirit = 0;
        m_nMind = 0;
        m_nStyle1 = -1;
        m_nStyle2 = -1;
    }
};

struct CCharGenStatsPanel {
    void SetStats(SCharGenStats* pStats);
};

struct CGuiManager {
    void CreatePanel(int nPanelID, int nFlags);
    CCharGenStatsPanel* GetPanel(int nPanelID);
};

struct CGuiHost {
    virtual CGuiManager* GetGuiManager(); // +0x00
};

extern int g_nAlternateTrigger;
extern int g_nDemoBuildMode;

struct CCharGenMainPanel {
    uint8_t m_pad00[0x28];
    CGuiHost* m_pHost;           // +0x28
    uint8_t m_pad2C[0x40A4];
    SCharGenStats* m_pStats;     // +0x40D0

    void OnButtonClicked(int nUnused, const void* pSource);
};

void CCharGenMainPanel::OnButtonClicked(int nUnused, const void* pSource) {
    (void)nUnused;
    if ((pSource == reinterpret_cast<const void*>(1) || pSource == &g_nAlternateTrigger) &&
        g_nDemoBuildMode != 1) {
        m_pHost->GetGuiManager()->CreatePanel(0x60, 0);

        if (m_pStats != 0) {
            m_pStats->Reset();
        } else {
            m_pStats = new SCharGenStats();
        }

        CGuiManager* pGui = m_pHost->GetGuiManager();
        CCharGenStatsPanel* pPanel = pGui->GetPanel(0x60);
        pPanel->SetStats(m_pStats);
    }
}
