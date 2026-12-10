// Function: je_crt_0055e540
// Address:  0x0055e540 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:00:29.456Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055e540
/*
 * Notes:
 * CGuiFooterAnchor::SetExtent (Engine_Runtime_CRT.cpp, 0x0055e540, 95 bytes) updates a GUI control's own bounding extent and aligns an owner-managed footer control directly above its top edge.
 * 
 * Parameters (thiscall, ret 0x4):
 * - pExtent (const SGuiExtent*): New 16-byte extent passed through to CGuiControlBase::SetExtent (0x51b8c0).
 * 
 * Key struct layout (CGuiFooterAnchor : CGuiControlBase):
 * - m_nTop (+0x08): Updated top Y coordinate of this control.
 * - m_pOwner (+0x28): CGuiOwnerProxy* with virtual GetOwnerView() at vtable slot 0 (+0x00).
 * - CGuiOwnerView::m_pContainer (+0x8C) -> CGuiLayoutContainer::m_pFooterControl (+0x174): Optional CGuiChildControl* whose SGuiExtent is at +0x04 and virtual SetExtent is at vtable slot 1 (+0x04).
 * 
 * Algorithm and side effects:
 * 1. Calls CGuiControlBase::SetExtent(pExtent) to update this control's geometry.
 * 2. Resolves pFooter = m_pOwner->GetOwnerView()->m_pContainer->m_pFooterControl.
 * 3. If pFooter is non-null, copies pFooter->m_rcExtent into a local SGuiExtent, sets rc.m_nTop = m_nTop - rc.m_nHeight so the footer sits flush above this control, and commits via virtual pFooter->SetExtent(&rc).
 * 
 * Compiler codegen notes:
 * Copying pFooter->m_rcExtent to a local SGuiExtent before subtracting rc.m_nHeight from m_nTop matches the 0x10-byte stack frame and register schedule with a single callee-saved esi.
 */

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiChildControl {
public:
    virtual void Unused00();
    virtual void SetExtent(const SGuiExtent* pExtent); // +0x04

    SGuiExtent m_rcExtent; // +0x04
};

class CGuiLayoutContainer {
public:
    uint32_t m_pad00[0x174 / 4];
    CGuiChildControl* m_pFooterControl; // +0x174
};

class CGuiOwnerView {
public:
    uint32_t m_pad00[0x8C / 4];
    CGuiLayoutContainer* m_pContainer; // +0x8C
};

class CGuiOwnerProxy {
public:
    virtual CGuiOwnerView* GetOwnerView(); // +0x00
};

class CGuiControlBase {
public:
    void SetExtent(const SGuiExtent* pExtent);
};

class CGuiFooterAnchor : public CGuiControlBase {
public:
    uint32_t m_pad00[2];
    int m_nTop;                  // +0x08
    uint32_t m_pad0C[(0x28 - 0x0C) / 4];
    CGuiOwnerProxy* m_pOwner;    // +0x28

    void SetExtent(const SGuiExtent* pExtent);
};

void CGuiFooterAnchor::SetExtent(const SGuiExtent* pExtent)
{
    CGuiControlBase::SetExtent(pExtent);
    CGuiChildControl* pFooter = m_pOwner->GetOwnerView()->m_pContainer->m_pFooterControl;
    if (pFooter != 0) {
        SGuiExtent rc = pFooter->m_rcExtent;
        rc.m_nTop = m_nTop - rc.m_nHeight;
        pFooter->SetExtent(&rc);
    }
}
