// Function: je_ui_00570ab0
// Address:  0x00570ab0 (876 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:56:13.895Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00570ab0
/*
 * Notes:
 * CPanelOptions::AdjustSlider (.\cpaneloptions.cpp, line 0x568, UI_GUI_Menus.cpp) adjusts an audio-options slider control by a signed step delta, updates its localized percentage label via custom token 0, applies the corresponding volume channel to the audio engine, and plays a GUI tick sound on 5% boundaries.
 * 
 * Parameters & Key Struct Fields:
 * - `this` (ECX, `CPanelOptions*`): `m_lstSliders` (+0x810, control list indexed via `GetControl(int)`), `m_nSliderCount` (+0xd00).
 * - `nDelta` (stack arg 0, `int`): signed increment applied to the slider's integer value.
 * - `pLabelCtrl` (stack arg 1, `CGuiControl*`): control cast via virtual `AsLabel()` (+0x44) to `CGuiLabel*` (`m_Text` at +0x1b8, `m_nControlId` at +0x1c4).
 * - `pSliderCtrl` (stack arg 2, `CGuiControl*`): control cast via virtual `AsSlider()` (+0x50) to `CGuiSlider*` (`m_nValue` at +0xac, `SetValue(int)`).
 * - Globals: `g_pExoBase` (`m_pDebug` +0x08, `m_pTlkTable` +0x10), `g_pAudioEngine`, `g_pAppManager` (`m_pGuiAudio` +0xb4), and `g_nSliderStrRefs[]` (StrRef lookup table indexed by slider position).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs a local `CExoString sValue` before verifying that both `pLabelCtrl->AsLabel()` and `pSliderCtrl->AsSlider()` are non-null.
 * 2. Searches `m_lstSliders` linearly for `pSliderCtrl` to determine slider index `i`; asserts at `.\cpaneloptions.cpp:0x568` if not found (`i >= m_nSliderCount`).
 * 3. Calls `pSlider->SetValue(pSlider->GetValue() + nDelta)`, formats `(m_nValue * 100) / 100` into a temporary `CExoString` assigned to `sValue`, installs it as custom TLK token `0`, and refreshes `pLabel->m_Text.SetStrRef(g_nSliderStrRefs[i])`.
 * 4. Switches on `pLabel->GetControlId()` via a 4-entry jump table (`0x87` master, `0x89` voice, `0x88` music, `0x8a` ambient), multiplying `(float)pSlider->GetValue() * 0.01f`, then also updates voice volume post-switch.
 * 5. Plays GUI audio cue `0xc` whenever `(pSlider->m_nValue * 100) % 5 == 0`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2 /EHsc /G7` emits a `0x18`-byte SEH frame for `sValue` and the scoped `sTemp`, `lea/add` multiply-by-100 sequences, `imul 0x51eb851f` for `/ 100`, `idiv 5` for `% 5`, and reuses the `pSliderCtrl` argument slot (`[esp+0x3c]`) for all five `fild` conversions, matching all 165 instructions exactly.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(int nValue);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

class CTlkTable {
public:
    void SetCustomToken(int nToken, const CExoString& sValue);
};

class CExoBase {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug;     // +0x08
    int m_nPad0c;
    CTlkTable* m_pTlkTable;  // +0x10
};

class CGuiText {
public:
    void SetStrRef(int nStrRef);
};

class CGuiLabel {
public:
    int m_nPad00[110];
    CGuiText m_Text;         // +0x1b8
    int m_nPad1bc[2];
    int m_nControlId;        // +0x1c4

    void SetStrRef(int nStrRef) { m_Text.SetStrRef(nStrRef); }
    int GetControlId() const { return m_nControlId; }
};

class CGuiSlider {
public:
    int m_nPad00[43];
    int m_nValue;            // +0xac

    void SetValue(int nVal);
    int GetValue() const { return m_nValue; }
};

class CGuiControl {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3c();
    virtual void Pad40();
    virtual CGuiLabel* AsLabel();   // +0x44
    virtual void Pad48();
    virtual void Pad4c();
    virtual CGuiSlider* AsSlider(); // +0x50
};

class CControlList {
public:
    CGuiControl* GetControl(int nIndex);
};

class CAudioEngine {
public:
    void SetMasterVolume(float fVol);
    void SetVoiceVolume(float fVol);
    void SetMusicVolume(float fVol);
    void SetAmbientVolume(float fVol);
};

class CGuiAudio {
public:
    void PlayGuiSound(int nSoundId);
};

class CAppManager {
public:
    int m_nPad00[45];
    CGuiAudio* m_pGuiAudio;  // +0xb4
};

extern CExoBase* g_pExoBase;
extern CAudioEngine* g_pAudioEngine;
extern CAppManager* g_pAppManager;
extern int g_nSliderStrRefs[];

class CPanelOptions {
public:
    int m_nPad00[516];
    CControlList m_lstSliders; // +0x810
    int m_nPad814[315];
    int m_nSliderCount;        // +0xd00

    int GetSliderCount() const { return m_nSliderCount; }
    void AdjustSlider(int nDelta, CGuiControl* pLabelCtrl, CGuiControl* pSliderCtrl);
};

void CPanelOptions::AdjustSlider(int nDelta, CGuiControl* pLabelCtrl, CGuiControl* pSliderCtrl) {
    CExoString sValue;

    if (pLabelCtrl->AsLabel()) {
        if (pSliderCtrl->AsSlider()) {
            CGuiLabel* pLabel = pLabelCtrl->AsLabel();
            CGuiSlider* pSlider = pSliderCtrl->AsSlider();

            int i;
            for (i = 0; i < GetSliderCount(); ++i) {
                if (m_lstSliders.GetControl(i) == pSliderCtrl) {
                    break;
                }
            }

            if (i >= GetSliderCount()) {
                g_pExoBase->m_pDebug->Assert(0x568, ".\\cpaneloptions.cpp", 0);
            }

            pSlider->SetValue(pSlider->GetValue() + nDelta);

            {
                CExoString sTemp((pSlider->m_nValue * 100) / 100);
                sValue = sTemp;
            }
            CTlkTable* pTlk = g_pExoBase->m_pTlkTable;
            pTlk->SetCustomToken(0, sValue);
            pLabel->m_Text.SetStrRef(g_nSliderStrRefs[i]);

            switch (pLabel->GetControlId()) {
                case 0x87:
                    g_pAudioEngine->SetMasterVolume((float)pSlider->GetValue() * 0.01f);
                    break;
                case 0x89:
                    g_pAudioEngine->SetVoiceVolume((float)pSlider->GetValue() * 0.01f);
                    break;
                case 0x88:
                    g_pAudioEngine->SetMusicVolume((float)pSlider->GetValue() * 0.01f);
                    break;
                case 0x8a:
                    g_pAudioEngine->SetAmbientVolume((float)pSlider->GetValue() * 0.01f);
                    break;
            }

            g_pAudioEngine->SetVoiceVolume((float)pSlider->GetValue() * 0.01f);

            if (((pSlider->m_nValue * 100) % 5) == 0) {
                g_pAppManager->m_pGuiAudio->PlayGuiSound(0xc);
            }
        }
    }
}
