// Function: je_crt_0056a090
// Address:  0x0056a090 (432 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:44:52.966Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056a090
/*
 * Notes:
 * CGuiExpandablePanel::SetExpandedState (VA 0x0056a090, 432 B, Engine_Runtime_CRT.cpp / GUI panel subsystem) toggles an expandable UI panel between its collapsed and expanded layout states over a specified animation duration.
 * 
 * Parameters & Layout:
 * - this (ECX): CGuiExpandablePanel* containing:
 *   - +0x0d4: m_collapsedCtrl (CGuiPanelSubControl: rect at +0xd8, anim channel at +0x128, current alpha float at +0x1d0)
 *   - +0x2c4: m_expandedCtrl (CGuiControlWithFlags: top anchor at +0x2cc, anim channel at +0x318, current alpha float at +0x3d8)
 *   - +0x848 & +0xa38: m_toggleControlA / m_toggleControlB (flag bitfields where bit 1 controls visibility/hidden state)
 *   - +0xda8: m_statusLabel (CGuiLabelControl)
 *   - +0x1260: m_bExpanded (int cached state)
 * - bExpanded (int, [esp+0x4]): target expanded state (0 = collapsed, nonzero = expanded).
 * - fDuration (float, [esp+0x8]): total transition time in seconds.
 * 
 * Algorithm & Side Effects:
 * 1. Early-outs if bExpanded == m_bExpanded; otherwise stores m_bExpanded and snapshots m_expandedCtrl.m_fAlpha.
 * 2. Selects g_expandedPanelRect (0x75b8c4, adjusting y = m_expandedCtrl.m_nTopOffset - h, fEndAlpha = 1.0f, fFadeDelay = fDuration) or g_collapsedPanelRect (0x75b8d4, fEndAlpha = 0.0f, fFadeDelay = 0.0f), and calls virtual SetActiveSubControl (vtable +0x08) on the appropriate subcontrol.
 * 3. Schedules a two-stage fade-out / rect-morph / fade-in sequence on m_collapsedCtrl.m_anim using fHalfDur = fDuration * 0.5f, and fades m_expandedCtrl.m_anim from fStartAlpha to fEndAlpha with step 0.01f.
 * 4. Updates the status label to TLK string 0x1c2e1 when collapsing, or refreshes the expanded title from m_expandedCtrl.GetActiveValue(1) when expanding.
 * 5. Sets bit 1 of both toggle control flag bitfields (+0x848 and +0xa38) to (bExpanded == 0).
 * 
 * Modding & Codegen Notes:
 * Modders can tune the global CExoRect bounds at 0x75b8c4/0x75b8d4 or TLK StrRef 0x1c2e1 to customize expanded panel geometry and collapsed header text. Assigning fEndAlpha before SetActiveSubControl matches the hoisted push 0 and [esp+0x10] store scheduling, while MSVC 7.1 reuses the dead bExpanded parameter slot for fFadeDelay.
 */

struct CExoRect {
    int x;
    int y;
    int w;
    int h;
};

class CGuiAnimChannel {
public:
    void AddFloatKey(float fStart, float fEnd, float fStep, float fDuration, float fDelay, int bLoop);
    void AddRectKey(const CExoRect* pStart, const CExoRect* pEnd, float fDelay, float fDuration, int bLoop);
};

struct CGuiPanelSubControl {
    unsigned char m_pad00[0x4];
    CExoRect m_rect;                  // +0x04 (+0xd8 from panel)
    unsigned char m_pad14[0x40];
    CGuiAnimChannel m_anim;           // +0x54 (+0x128 from panel)
    unsigned char m_pad55[0xa7];
    float m_fAlpha;                   // +0xfc (+0x1d0 from panel)
    unsigned char m_pad100[0xf0];     // total size 0x1f0
};

struct CGuiControlWithFlags {
    unsigned char m_pad00[0x8];
    int m_nTopOffset;                 // +0x08 (+0x2cc from panel)
    unsigned char m_pad0c[0x48];
    CGuiAnimChannel m_anim;           // +0x54 (+0x318 from panel)
    unsigned char m_pad55[0xbf];
    float m_fAlpha;                   // +0x114 (+0x3d8 from panel)

    int GetActiveValue(int bFlag);
};

struct CGuiFlagControl {
    unsigned int m_bBit0 : 1;
    unsigned int m_bHidden : 1;
    unsigned char m_pad04[0x1ec];

    void SetHidden(int bHidden) { m_bHidden = bHidden; }
};

struct CGuiLabelControl {
    void SetStrRef(int nStrRef);
};

extern CExoRect g_expandedPanelRect;
extern CExoRect g_collapsedPanelRect;

class CGuiExpandablePanel {
public:
    virtual void V00();
    virtual void V04();
    virtual void SetActiveSubControl(void* pControl, int bImmediate); // +0x08

    unsigned char m_pad04[0xd0];
    CGuiPanelSubControl m_collapsedCtrl;  // +0xd4 (rect +0xd8, anim +0x128, alpha +0x1d0)
    CGuiControlWithFlags m_expandedCtrl;  // +0x2c4 (top +0x2cc, anim +0x318, alpha +0x3d8)
    unsigned char m_pad3dc[0x46c];
    CGuiFlagControl m_aToggleControls[2]; // +0x848, +0xa38 (stride 0x1f0)
    unsigned char m_padc28[0x180];
    CGuiLabelControl m_statusLabel;       // +0xda8
    unsigned char m_padaa9[0x4b7];
    int m_bExpanded;                      // +0x1260

    void RefreshExpandedTitle(int nValue);
    void SetExpandedState(int bExpanded, float fDuration);
};

void CGuiExpandablePanel::SetExpandedState(int bExpanded, float fDuration) {
    if (bExpanded == m_bExpanded) {
        return;
    }
    m_bExpanded = bExpanded;

    float fStartAlpha = m_expandedCtrl.m_fAlpha;
    float fEndAlpha;
    float fFadeDelay;
    CExoRect targetRect;

    if (bExpanded) {
        targetRect = g_expandedPanelRect;
        targetRect.y = m_expandedCtrl.m_nTopOffset - targetRect.h;
        fEndAlpha = 1.0f;
        SetActiveSubControl(&m_expandedCtrl, 0);
        fFadeDelay = fDuration;
    } else {
        targetRect = g_collapsedPanelRect;
        fEndAlpha = 0.0f;
        SetActiveSubControl(&m_collapsedCtrl, 0);
        fFadeDelay = 0.0f;
    }

    float fHalfDur = fDuration * 0.5f;
    m_collapsedCtrl.m_anim.AddFloatKey(m_collapsedCtrl.m_fAlpha, 0.0f, 0.05f, fHalfDur, 0.0f, 0);
    m_collapsedCtrl.m_anim.AddRectKey(&m_collapsedCtrl.m_rect, &targetRect, 0.0f, fHalfDur, 0);
    m_collapsedCtrl.m_anim.AddFloatKey(0.0f, 1.0f, 0.05f, fHalfDur, fHalfDur, 1);
    m_expandedCtrl.m_anim.AddFloatKey(fStartAlpha, fEndAlpha, 0.01f, fDuration, fFadeDelay, 0);

    if (!bExpanded) {
        m_statusLabel.SetStrRef(0x1c2e1);
    } else {
        RefreshExpandedTitle(m_expandedCtrl.GetActiveValue(1));
    }

    m_aToggleControls[0].SetHidden(bExpanded == 0);
    m_aToggleControls[1].SetHidden(bExpanded == 0);
}
