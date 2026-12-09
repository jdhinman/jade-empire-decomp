// Function: je_crt_005719c0
// Address:  0x005719c0 (751 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:43:53.035Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005719c0
/*
 * Notes:
 * CGuiGameplayOptionsPanel::CycleOptionValue (0x005719c0, 751 bytes) handles left/right selector cycling on the Jade Empire gameplay options menu, including special-case locking and alpha-fading logic for the Jade Master difficulty setting.
 * 
 * Parameters and key structures:
 * - this (ECX): CGuiGameplayOptionsPanel containing m_AcceptButton (+0x318, with m_fAlpha at +0x38c), m_SecondaryButton (+0x8a0), m_RowControls (+0xef0, item count at +0x13e0), m_ValueSelectors (+0x143c), m_DescriptionLabel (+0x1b40), and m_bDebugDifficultySwitch (+0x1d70).
 * - nDirection (stack +0x4): cyclic step delta (+1 or -1).
 * - pControl (stack +0x8): clicked arrow CGuiControl whose GetParent() (vtable +0x44) identifies the enclosing option row (m_nControlId at +0x1c4, selector value at +0x4c, label at +0x1b8, alpha at +0x1e4).
 * - g_pGameApp (0x76c924): tracks m_bJadeMasterUnlocked (+0xed4c) and m_bIsJadeMasterMode (+0xed50).
 * 
 * Algorithm and side effects:
 * 1. Queries pControl->GetParent(); exits early if null. Searches m_RowControls linearly to find the row index, then fetches the paired selector from m_ValueSelectors.
 * 2. Uses modulo 4 when nControlId == 0x9b (Difficulty) and modulo 3 otherwise, computing (nCurValue + nOptionCount + nDirection) % nOptionCount.
 * 3. Updates m_DescriptionLabel from g_anOptionDescStrRefs[row][val] (0x6ff1b0) and the selector label from g_anOptionValueStrRefs[val] (0x6ff198), then stores nNewValue.
 * 4. For Difficulty (0x9b), selecting Jade Master (value 3) dims the selector to 0.3f and fades m_AcceptButton from 1.0f to 0.3f unless m_bDebugDifficultySwitch is set, then displays either a debug CExoString notice or one of three localized StrRefs (0x1fcea, 0x1fceb, 0x1fc9a). Switching away from Jade Master while already in Jade Master mode dims and fades both buttons unless debug switching is enabled; otherwise restores alpha to 1.0f.
 * 
 * Compiler details:
 * Compiled with MSVC 7.1 (/O2 /EHsc /G7). Caching m_RowControls.m_nCount keeps the loop bound in EBP, and loading pSelector->m_nValue into a local prevents LEA folding of nOptionCount + nDirection while aligning scratch-register coloring. A single CExoString temporary in the debug branch produces a one-state SEH unwind frame (0x10 local bytes).
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString(const char* pText);
    ~CExoString();
};

class CGuiTextLabel {
public:
    void SetText(const CExoString* pText);
    void SetTextByStrRef(uint32_t nStrRef);
};

class CGuiButton {
public:
    unsigned char m_pad00[0x74];
    float m_fAlpha; // +0x74 (0x318 + 0x74 = 0x38c)

    void StartAlphaFade(float fStartAlpha, float fEndAlpha, float fStep, float fDuration, int32_t nParam5, int32_t nParam6);
};

class CGuiControl {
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
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual CGuiControl* GetParent(); // +0x44

    unsigned char m_pad04[0x48];
    int32_t m_nValue; // +0x4c
    unsigned char m_pad50[0x168];
    CGuiTextLabel m_Label; // +0x1b8 (1 byte if empty? Make sure padding matches)
    unsigned char m_pad1B9[0x0b];
    int32_t m_nControlId; // +0x1c4
    unsigned char m_pad1C8[0x1c];
    float m_fAlpha; // +0x1e4
};

class CGuiControlList {
public:
    unsigned char m_pad00[0x4f0];
    int32_t m_nCount; // +0x4f0 (0xef0 + 0x4f0 = 0x13e0)

    CGuiControl* GetControlAt(int32_t nIndex);
};

struct CGameApp {
    unsigned char m_pad00[0xed4c];
    int32_t m_bJadeMasterUnlocked; // +0xed4c
    int32_t m_bIsJadeMasterMode;   // +0xed50
};

extern CGameApp* g_pGameApp;
extern uint32_t g_anOptionValueStrRefs[4];
extern uint32_t g_anOptionDescStrRefs[4][4];

class CGuiGameplayOptionsPanel {
public:
    unsigned char m_pad00[0x318];
    CGuiButton m_AcceptButton; // +0x318 (m_fAlpha at +0x38c)
    unsigned char m_pad390[0x510];
    CGuiButton m_SecondaryButton; // +0x8a0
    unsigned char m_pad918[0x5d8];
    CGuiControlList m_RowControls; // +0xef0 (m_nCount at +0x13e0)
    unsigned char m_pad13E4[0x58];
    CGuiControlList m_ValueSelectors; // +0x143c
    unsigned char m_pad1930[0x210];
    CGuiTextLabel m_DescriptionLabel; // +0x1b40
    unsigned char m_pad1B41[0x22f];
    int32_t m_bDebugDifficultySwitch; // +0x1d70

    void CycleOptionValue(int32_t nDirection, CGuiControl* pControl);
};

void CGuiGameplayOptionsPanel::CycleOptionValue(int32_t nDirection, CGuiControl* pControl) {
    int32_t nRowIndex = -1;
    if (!pControl->GetParent()) {
        return;
    }

    CGuiControl* pParent = pControl->GetParent();
    int32_t nControlId = pParent->m_nControlId;

    int32_t nRowCount = m_RowControls.m_nCount;
    for (int32_t i = 0; i < nRowCount; i++) {
        if (m_RowControls.GetControlAt(i) == pParent) {
            nRowIndex = i;
            break;
        }
    }

    CGuiControl* pSelector = m_ValueSelectors.GetControlAt(nRowIndex);
    if (!pSelector) {
        return;
    }

    int32_t nOptionCount = 4;
    if (nControlId != 0x9b) {
        nOptionCount = 3;
    }
    int32_t nCurValue = pSelector->m_nValue;
    int32_t nNewValue = (nCurValue + nOptionCount + nDirection) % nOptionCount;

    m_DescriptionLabel.SetTextByStrRef(g_anOptionDescStrRefs[nRowIndex][nNewValue]);
    pSelector->m_Label.SetTextByStrRef(g_anOptionValueStrRefs[nNewValue]);
    pSelector->m_nValue = nNewValue;

    if (nControlId == 0x9b) {
        if (nNewValue == 3) {
            if (m_bDebugDifficultySwitch) {
                pSelector->m_fAlpha = 1.0f;
            } else {
                pSelector->m_fAlpha = 0.3f;
                if (m_AcceptButton.m_fAlpha > 0.3f) {
                    m_AcceptButton.StartAlphaFade(1.0f, 0.3f, 0.05f, 0.5f, 0, 1);
                }
            }

            if (m_bDebugDifficultySwitch) {
                CExoString sDebugMsg("Ability to change in and out of Jade Master difficulty is currently enabled for debugging purposes.");
                m_DescriptionLabel.SetText(&sDebugMsg);
            } else if (g_pGameApp->m_bIsJadeMasterMode) {
                m_DescriptionLabel.SetTextByStrRef(0x1fcea);
            } else if (g_pGameApp->m_bJadeMasterUnlocked) {
                m_DescriptionLabel.SetTextByStrRef(0x1fceb);
            } else {
                m_DescriptionLabel.SetTextByStrRef(0x1fc9a);
            }
        } else {
            if (g_pGameApp->m_bIsJadeMasterMode && !m_bDebugDifficultySwitch) {
                pSelector->m_fAlpha = 0.3f;
                if (m_AcceptButton.m_fAlpha > 0.3f) {
                    m_AcceptButton.StartAlphaFade(1.0f, 0.3f, 0.05f, 0.5f, 0, 1);
                    m_SecondaryButton.StartAlphaFade(1.0f, 0.3f, 0.05f, 0.5f, 0, 1);
                }
            } else {
                pSelector->m_fAlpha = 1.0f;
                if (m_AcceptButton.m_fAlpha < 1.0f) {
                    m_AcceptButton.StartAlphaFade(0.3f, 1.0f, 0.05f, 0.5f, 0, 1);
                }
            }
        }
    }
}
