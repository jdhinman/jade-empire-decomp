// Function: je_crt_0057b520
// Address:  0x0057b520 (321 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:01:44.816Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057b520
/*
 * Notes:
 * CGuiOptionsPanel::OnControlClicked (0x0057b520, 321 bytes) handles UI click/selection events on the options/customization panel, showing localized tooltip dialogs for three dedicated buttons or synchronizing a changed option across all four embedded option groups.
 * 
 * Parameters:
 * - this (ecx): CGuiOptionsPanel* containing CTooltipProvider* m_pTooltipProvider (+0x28), COptionGroup m_aGroups[4] (+0xC74, stride 0x54C), CGuiControl m_btnToggleA (+0x2CC0), m_nToggleFlags (+0x2F7C), m_btnActionB (+0x2F84), m_btnActionC (+0x3248), and CPreviewController m_preview (+0x390C).
 * - pControl (CGuiControl*): clicked or activated control.
 * - nEvent (int32_t): event identifier (unused).
 * 
 * Algorithm and side effects:
 * 1. If pControl == &m_btnToggleA, displays tooltip StrRef 0x1FC54 when (m_nToggleFlags & 0x40) is set or 0x1FC55 otherwise (via SetTextByStrRef vtable +0x00 -> CTooltipBox::Show at 0x00560520) and returns.
 * 2. If pControl == &m_btnActionB or &m_btnActionC, displays StrRef 0x1FC56 or 0x15A2A respectively and returns.
 * 3. Otherwise checks a function-local static reentrancy guard (0x0076cc90), pControl->IsSelected() (vtable +0x48), and pControl->m_pOwner (+0x28)->GetOptionGroup() (vtable +0x10).
 * 4. Sets the reentrancy guard to 1, reads nOptionId (int16_t at +0x51E) and m_nValue (int16_t at +0x520) from the active group, and syncs the other three groups via SelectOption(nOptionId, 0) (0x00523a40) and SetOptionValue(m_nValue, 1) (0x00522cb0).
 * 5. If a player creature exists (0x00424700), calls m_preview.RefreshOption(nOptionId) (0x0040a8e0), then clears the reentrancy guard to 0.
 * 
 * Codegen notes: Declaring the reentrancy guard as a function-local static lets MSVC 7.1 prove non-aliasing with pControl->m_pOwner and schedule the vtable load ahead of storing 1 into the guard.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef short int16_t;

class CTooltipBox {
public:
    void Show();
};

class CTooltipProvider {
public:
    virtual CTooltipBox* SetTextByStrRef(uint32_t nStrRef);
};

class COptionGroup {
public:
    uint8_t m_pad00[0x51E];
    int16_t m_nOptionId;
    int16_t m_nValue;
    uint8_t m_pad522[0x2A];

    void SelectOption(int32_t nOptionId, int32_t bNotify);
    void SetOptionValue(int16_t nValue, int32_t bNotify);
};

class COptionOwner {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual COptionGroup* GetOptionGroup();
};

class CGuiControl {
public:
    uint8_t m_pad04[0x24];
    COptionOwner* m_pOwner;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual int32_t IsSelected();
};

class CPreviewController {
public:
    void RefreshOption(int32_t nOptionId);
};

struct CPlayerCreature;

class CServerExoApp {
public:
    CPlayerCreature* GetPlayerCreature();
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CGuiOptionsPanel {
public:
    uint8_t m_pad00[0x28];
    CTooltipProvider* m_pTooltipProvider;
    uint8_t m_pad2C[0xC48];
    COptionGroup m_aGroups[4];
    uint8_t m_pad21A4[0xB1C];
    CGuiControl m_btnToggleA;
    uint8_t m_pad2CEC[0x290];
    uint8_t m_nToggleFlags;
    uint8_t m_pad2F7D[0x07];
    CGuiControl m_btnActionB;
    uint8_t m_pad2FB0[0x298];
    CGuiControl m_btnActionC;
    uint8_t m_pad3274[0x698];
    CPreviewController m_preview;

    void OnControlClicked(CGuiControl* pControl, int32_t nEvent);
};

void CGuiOptionsPanel::OnControlClicked(CGuiControl* pControl, int32_t nEvent) {
    if (pControl == &m_btnToggleA) {
        if (m_nToggleFlags & 0x40) {
            m_pTooltipProvider->SetTextByStrRef(0x1FC54)->Show();
        } else {
            m_pTooltipProvider->SetTextByStrRef(0x1FC55)->Show();
        }
        return;
    }

    if (pControl == &m_btnActionB) {
        m_pTooltipProvider->SetTextByStrRef(0x1FC56)->Show();
        return;
    }

    if (pControl == &m_btnActionC) {
        m_pTooltipProvider->SetTextByStrRef(0x15A2A)->Show();
        return;
    }

    static int32_t s_bUpdatingOptionGroups = 0;
    if (!s_bUpdatingOptionGroups && pControl->IsSelected() && pControl->m_pOwner->GetOptionGroup()) {
        s_bUpdatingOptionGroups = 1;
        COptionGroup* pGroup = pControl->m_pOwner->GetOptionGroup();
        int32_t nOptionId = pGroup->m_nOptionId;

        for (int32_t i = 0; i < 4; ++i) {
            if (pGroup != &m_aGroups[i]) {
                m_aGroups[i].SelectOption(nOptionId, 0);
                m_aGroups[i].SetOptionValue(pGroup->m_nValue, 1);
            }
        }

        if (g_pAppManager->m_pServerExoApp->GetPlayerCreature()) {
            m_preview.RefreshOption(nOptionId);
        }

        s_bUpdatingOptionGroups = 0;
    }
}
