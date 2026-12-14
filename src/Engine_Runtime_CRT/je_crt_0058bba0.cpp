// Function: je_crt_0058bba0
// Address:  0x0058bba0 (512 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:05:22.628Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058bba0
/*
 * Notes:
 * Handles focus changes on an Aurora UI options/selection panel (CUIOptionsPanel), switching the focus/normal border textures of two display boxes (m_Box0 at +0x4B8 and m_Box1 at +0x6A8) and updating the context-sensitive help string reference displayed by the parent GUI system.
 * 
 * Class & Layout (CUIOptionsPanel):
 * - +0x28 m_pParent: CUIParent* (GetGuiSystem at vtable+0x00, returning CGuiSystem* with SetHelpStrRef at 0x00560520).
 * - +0xD4 m_bToggleFlag: int selecting between help StrRefs 0x1FBFA (false) and 0x1FBFB (true) when m_BtnB is focused.
 * - +0x4B8 m_Box0, +0x6A8 m_Box1: CUIControl subobjects (GetFrame at vtable+0x40 returning CUIFrame* with CUIBorder at +0xF0; SetFocusTexture at 0x00526ad0, SetNormalTexture at 0x00526a30).
 * - +0xE98 m_BtnC, +0x115C m_BtnA, +0x1420 m_BtnB: three action buttons compared by address against pControl.
 * 
 * Algorithm & Side Effects:
 * - If pControl is &m_BtnA, &m_BtnB, or &m_BtnC, sets both boxes' focus border to CResRef("UI_EX_BORDER2") and normal border to CResRef("UI_EX_BORDER1"); otherwise sets both focus and normal borders on both boxes to CResRef("MAINSELECT").
 * - Updates the GUI help text StrRef: 0x1FBF9 for m_BtnC, 0x1FBFA/0x1FBFB (based on m_bToggleFlag) for m_BtnB, 0x15A2A for m_BtnA, and 0x1FCE4 for any other control.
 * 
 * Compiler Codegen Notes:
 * - Scoping each CResRef in its own block with a separate CUIFrame* pFrame = m_BoxN.GetFrame() statement allows MSVC 7.1 to reuse a single 0x10-byte stack slot, load vtables directly from [esi+0x4b8]/[esi+0x6a8], and tail-merge the final SetNormalTexture and SetHelpStrRef calls.
 */

struct CResRef {
    int m_aData[4];

    CResRef(const char* szName);
};

struct CUIBorder {
    void SetNormalTexture(const CResRef* pRes, int nFlag); // 0x526a30
    void SetFocusTexture(const CResRef* pRes, int nFlag);  // 0x526ad0
};

struct CUIFrame {
    unsigned char m_pad00[0xF0];
    CUIBorder m_Border; // +0xF0
};

struct CUIControl {
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual CUIFrame* GetFrame(); // +0x40
};

struct CGuiSystem {
    void SetHelpStrRef(int nStrRef);
};

struct CUIParent {
    virtual CGuiSystem* GetGuiSystem(); // +0x00
};

class CUIOptionsPanel {
public:
    unsigned char m_pad00[0x28];
    CUIParent* m_pParent;        // +0x28
    unsigned char m_pad2C[0xA8];
    int m_bToggleFlag;           // +0xD4
    unsigned char m_padD8[0x3E0];
    CUIControl m_Box0;           // +0x4B8
    unsigned char m_pad4BC[0x1EC];
    CUIControl m_Box1;           // +0x6A8
    unsigned char m_pad6AC[0x7EC];
    CUIControl m_BtnC;           // +0xE98
    unsigned char m_padE9C[0x2C0];
    CUIControl m_BtnA;           // +0x115C
    unsigned char m_pad1160[0x2C0];
    CUIControl m_BtnB;           // +0x1420

    void OnControlFocused(CUIControl* pControl, int nUnused);
};

void CUIOptionsPanel::OnControlFocused(CUIControl* pControl, int nUnused) {
    if (pControl == &m_BtnA || pControl == &m_BtnB || pControl == &m_BtnC) {
        {
            CResRef res("UI_EX_BORDER2");
            CUIFrame* pFrame = m_Box0.GetFrame();
            pFrame->m_Border.SetFocusTexture(&res, 0);
        }
        {
            CResRef res("UI_EX_BORDER1");
            CUIFrame* pFrame = m_Box0.GetFrame();
            pFrame->m_Border.SetNormalTexture(&res, 0);
        }
        {
            CResRef res("UI_EX_BORDER2");
            CUIFrame* pFrame = m_Box1.GetFrame();
            pFrame->m_Border.SetFocusTexture(&res, 0);
        }
        {
            CResRef res("UI_EX_BORDER1");
            CUIFrame* pFrame = m_Box1.GetFrame();
            pFrame->m_Border.SetNormalTexture(&res, 0);
        }
    } else {
        {
            CResRef res("MAINSELECT");
            CUIFrame* pFrame = m_Box0.GetFrame();
            pFrame->m_Border.SetFocusTexture(&res, 0);
        }
        {
            CResRef res("MAINSELECT");
            CUIFrame* pFrame = m_Box0.GetFrame();
            pFrame->m_Border.SetNormalTexture(&res, 0);
        }
        {
            CResRef res("MAINSELECT");
            CUIFrame* pFrame = m_Box1.GetFrame();
            pFrame->m_Border.SetFocusTexture(&res, 0);
        }
        {
            CResRef res("MAINSELECT");
            CUIFrame* pFrame = m_Box1.GetFrame();
            pFrame->m_Border.SetNormalTexture(&res, 0);
        }
    }

    if (pControl == &m_BtnC) {
        m_pParent->GetGuiSystem()->SetHelpStrRef(0x1fbf9);
    } else if (pControl == &m_BtnB) {
        if (!m_bToggleFlag) {
            m_pParent->GetGuiSystem()->SetHelpStrRef(0x1fbfa);
        } else {
            m_pParent->GetGuiSystem()->SetHelpStrRef(0x1fbfb);
        }
    } else if (pControl == &m_BtnA) {
        m_pParent->GetGuiSystem()->SetHelpStrRef(0x15a2a);
    } else {
        m_pParent->GetGuiSystem()->SetHelpStrRef(0x1fce4);
    }
}
