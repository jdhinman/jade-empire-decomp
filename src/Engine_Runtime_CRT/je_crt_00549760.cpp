// Function: je_crt_00549760
// Address:  0x00549760 (393 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:57:54.878Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00549760
/*
 * Notes:
 * CGuiStyleIndicator::UpdateCombatStyle(uint8_t nStyleIndex, uint8_t bAlternate) updates the HUD combat style indicator widget's fade animation and icon texture when the active combat style slot changes.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGuiStyleIndicator* GUI widget with vtable at +0x00 (virtual SetVisible(bool) at +0x3c), current widget alpha m_fAlpha (float) at +0x50, embedded CGuiFadeController m_fadeController at +0x80, and embedded CGuiIconElement m_iconElement at +0x1c4.
 * - nStyleIndex ([esp+0x40]): 8-bit combat style index (0xFF indicates no active style / clear state).
 * - bAlternate ([esp+0x44]): 8-bit flag selecting alternate icon variant passed to GetCombatStyleIcon.
 * - Global g_pClientExoApp (+0xa0 -> m_pInternal) provides GetControlledCreature().
 * 
 * Algorithm & Side Effects:
 * - When nStyleIndex != 0xFF, queries the controlled creature's style display name into a local 12-byte CExoString, resets the fade controller to (1.0, 0.0, 1.0, 0.0, 0.0, 0), and if the style name length is positive starts a fade-in/hold/fade-out pulse (0.0, 1.0, 0.025, 2.0, 1.0, 1).
 * - Re-queries the controlled creature; if null, hides the indicator via virtual SetVisible(false) and returns. Otherwise resolves the 16-byte CResRef icon via GetCombatStyleIcon(&iconResRef, nStyleIndex, bAlternate) and applies it to m_iconElement.SetTexture(&iconResRef, 0).
 * - When nStyleIndex == 0xFF, fades out from the current alpha GetAlpha() to 0.0 (0.025, 2.0, 1.0, 0) and clears the local style name string to "".
 * 
 * Codegen Details:
 * - The named local 16-byte CResRef buffer triggers a /GS stack security cookie (+0x2c frame) alongside C++ EH (fs:0x0) for the 12-byte CExoString destructor. Early returns shrink-wrap ebp/esi saves into the non-0xFF branch, inline GetInternal() aligns eax/edx scratch phase, and inline GetAlpha() reproduces the float spill through the dead nStyleIndex parameter slot.
 */

struct CResRef {
    char m_resRef[16];
};

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    CExoString& operator=(const char* pszText);
    int32_t GetLength() const;
};

class CGuiFadeController {
public:
    uint8_t m_pad00[0x144];
    void SetFade(float fStartAlpha, float fEndAlpha, float fFadeIn, float fHold, float fFadeOut, int32_t bReset);
};

class CGuiIconElement {
public:
    uint8_t m_pad00[0x60];
    void SetTexture(const CResRef* pResRef, int32_t bForce);
};

class CClientCreature {
public:
    CExoString GetCombatStyleName(int32_t nStyleIndex);
    void GetCombatStyleIcon(CResRef* pOutResRef, int32_t nStyleIndex, int32_t bAlternate);
};

class CClientExoAppInternal {
public:
    CClientCreature* GetControlledCreature();
};

class CClientExoApp {
public:
    uint8_t m_pad00[0xa0];
    CClientExoAppInternal* m_pInternal;
    CClientExoAppInternal* GetInternal() { return m_pInternal; }
};

extern CClientExoApp* g_pClientExoApp;

class CGuiStyleIndicator {
public:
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
    virtual void SetVisible(bool bVisible);

    uint8_t m_pad04[0x4c];
    float m_fAlpha;
    uint8_t m_pad54[0x2c];
    CGuiFadeController m_fadeController;
    CGuiIconElement m_iconElement;

    float GetAlpha() const { return m_fAlpha; }
    void UpdateCombatStyle(uint8_t nStyleIndex, uint8_t bAlternate);
};

void CGuiStyleIndicator::UpdateCombatStyle(uint8_t nStyleIndex, uint8_t bAlternate) {
    CExoString sStyleName;
    CResRef iconResRef;

    if (nStyleIndex != 0xFF) {
        sStyleName = g_pClientExoApp->GetInternal()->GetControlledCreature()->GetCombatStyleName(nStyleIndex);
        m_fadeController.SetFade(1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0);

        if (sStyleName.GetLength() > 0) {
            m_fadeController.SetFade(0.0f, 1.0f, 0.025f, 2.0f, 1.0f, 1);
        }

        CClientCreature* pCreature = g_pClientExoApp->GetInternal()->GetControlledCreature();
        if (pCreature == 0) {
            SetVisible(false);
            return;
        }

        pCreature->GetCombatStyleIcon(&iconResRef, nStyleIndex, bAlternate);
        m_iconElement.SetTexture(&iconResRef, 0);
        return;
    }

    m_fadeController.SetFade(GetAlpha(), 0.0f, 0.025f, 2.0f, 1.0f, 0);
    sStyleName = "";
}
