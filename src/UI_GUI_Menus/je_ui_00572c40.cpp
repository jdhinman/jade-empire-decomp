// Function: je_ui_00572c40
// Address:  0x00572c40 (425 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:28:51.558Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00572c40
/*
 * Notes:
 * GUI options panel event handler (CGuiGameplayOptionsPanel::OnMenuEvent) that reloads profile gameplay settings and synchronizes toggle controls and labels.
 * 
 * Parameters & Key Offsets:
 * - __thiscall(int32_t nEventId, void* pEventParam), ret 0x8. Early-returns unless pEventParam equals (void*)1 or &g_nOptionsEventToken (0x75b528).
 * - CGuiGameplayOptionsPanel: +0xef0 m_aOptionControls, +0x13e0 m_nOptionCount, +0x143c m_aLabelControls, +0x1db4 m_nDifficulty.
 * - CGameOptions (0x220-byte stack object): +0xc4 m_nDifficulty, +0xcc m_bOptionCC, +0xd4 m_bOptionD4.
 * - CGuiOptionControl: +0x28c m_text (CGuiText), +0x2c8 bit 0 m_bChecked. CGuiLabelControl: +0x1c4 m_nStrRef.
 * 
 * Algorithm & Side Effects:
 * - Constructs and loads a local CGameOptions profile snapshot, then iterates i = 0..m_nOptionCount-1.
 * - For each non-null option/label pair retrieved via virtual slots +0x4c and +0x40, switches on pLabel->m_nStrRef (0x2d2e, 0xa81e, 0x12342) to update pOption->m_bChecked.
 * - For non-0xab entries in g_aOptionControlTypes (0x6ff1d0), updates pOption->m_text to StrRef 0x93 (On) or 0x94 (Off). Copies m_nDifficulty and calls RefreshControls(0).
 * 
 * Codegen:
 * - The 0x220-byte local CGameOptions with embedded char buffers triggers MSVC 7.1 /GS security cookie and SEH (fs:[0]). Using an inline SetChecked(int32_t) setter reproduces neg/sbb/add for case 0x2d2e instead of sete.
 */

struct CGameOptions {
    char m_pad00[0xc4];
    int32_t m_nDifficulty;
    int32_t m_nFieldC8;
    uint32_t m_bOptionCC;
    int32_t m_nFieldD0;
    uint32_t m_bOptionD4;
    char m_padD8[0x220 - 0xd8];

    CGameOptions();
    ~CGameOptions();
    void LoadFromProfile();
    int32_t IsOptionDisabled();
};

struct CGuiText {
    void SetStrRef(int32_t nStrRef);
};

struct CGuiOptionControl {
    uint8_t m_pad00[0x28c];
    CGuiText m_text;
    uint8_t m_pad28D[0x2c8 - 0x28d];
    uint32_t m_bChecked : 1;

    void SetChecked(int32_t bChecked) {
        m_bChecked = bChecked;
    }
};

struct CGuiLabelControl {
    uint8_t m_pad00[0x1c4];
    int32_t m_nStrRef;
};

struct CGuiSlotEntry {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual CGuiLabelControl* GetLabelControl();    // +0x40
    virtual void VFunc17();
    virtual void VFunc18();
    virtual CGuiOptionControl* GetOptionControl();  // +0x4c
};

struct CGuiControlArray {
    CGuiSlotEntry* GetEntry(int32_t nIndex);
};

extern int32_t g_aOptionControlTypes[];
extern int32_t g_nOptionsEventToken;

class CGuiGameplayOptionsPanel {
public:
    uint8_t m_pad00[0xef0];
    CGuiControlArray m_aOptionControls;
    uint8_t m_padEF1[0x13e0 - 0xef1];
    int32_t m_nOptionCount;
    uint8_t m_pad13E4[0x143c - 0x13e4];
    CGuiControlArray m_aLabelControls;
    uint8_t m_pad143D[0x1db4 - 0x143d];
    int32_t m_nDifficulty;

    void RefreshControls(int32_t bImmediate);
    void OnMenuEvent(int32_t nEventId, void* pEventParam);
};

void CGuiGameplayOptionsPanel::OnMenuEvent(int32_t nEventId, void* pEventParam) {
    if (pEventParam != (void*)1 && pEventParam != &g_nOptionsEventToken) {
        return;
    }

    CGameOptions options;
    options.LoadFromProfile();

    int32_t nCount = m_nOptionCount;
    for (int32_t i = 0; i < nCount; ++i) {
        CGuiOptionControl* pOption = m_aOptionControls.GetEntry(i)->GetOptionControl();
        CGuiLabelControl* pLabel = m_aLabelControls.GetEntry(i)->GetLabelControl();
        if (pOption != 0 && pLabel != 0) {
            switch (pLabel->m_nStrRef) {
            case 0x2d2e:
                pOption->SetChecked(options.IsOptionDisabled() == 0);
                break;
            case 0xa81e:
                pOption->m_bChecked = options.m_bOptionCC;
                break;
            case 0x12342:
                pOption->m_bChecked = options.m_bOptionD4;
                break;
            }
            if (g_aOptionControlTypes[i] != 0xab) {
                pOption->m_text.SetStrRef(pOption->m_bChecked ? 0x93 : 0x94);
            }
        }
    }

    m_nDifficulty = options.m_nDifficulty;
    RefreshControls(0);
}
