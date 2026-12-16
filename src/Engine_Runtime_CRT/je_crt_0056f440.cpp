// Function: je_crt_0056f440
// Address:  0x0056f440 (617 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:21:07.294Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056f440
/*
 * Notes:
 * CPanelOptionsAudio::OnScrollVal (VA 0x0056f440, 617 bytes, 94 instructions, Engine_Runtime_CRT / Audio Options GUI panel) handles slider value changes on the Audio Options screen, formatting the numeric percentage label via TLK custom token 0 and immediately applying the normalized [0.0, 1.0] float volume to the corresponding CExoSound channel. ABI: C++ __thiscall member function on CPanelOptionsAudio (`this` in ECX, 2 stack arguments, `ret 0x8`: `CGuiControl* pControl` at [esp+0x28] and `int nValue` at [esp+0x2c]; returns void; 0x0c-byte local frame with C++ SEH `fs:0x0` protecting the scoped 12-byte CExoString temporary). Key struct layouts & callees: `CPanelOptionsAudio` embeds `CGuiListBox m_listOptions` at +0x2c4 and `int16_t m_nSelectedIndex` at +0x7e2; `CGuiControl` vtable slot 20 (+0x50) updates the slider visual and slot 17 (+0x44) fetches the child text control owning `CGuiLabelText m_cLabelText` at +0x1b8 (with `m_nStrRef` at +0x1c4 = +0x1b8 + 0x0c); `CExoBase::m_pTlkTable` lives at +0x10. Calls `CGuiListBox::GetItem` (0x00521bd0), `CExoString::CExoString(int)` (0x00653650), `CTlkTable::SetCustomToken` (0x0065b170), `CExoString::~CExoString` (0x005a1a50), `CGuiLabelText::SetStrRef` (0x005292f0), and switches on `m_nStrRef` (0x87..0x8a via a 4-entry jump table) to call `CExoSound::SetSoundFXVolume` (0x0066b070), `SetSliderVolume` (0x0066b6f0), `SetMusicVolume` (0x00669650), or `SetVoiceVolume` (0x0066b410) with `(float)nValue * 0.01f`, followed by an unconditional `SetSliderVolume((float)nValue * 0.01f)`. Edge cases: assumes `pControl`, `GetItem(m_nSelectedIndex)`, `GetTextControl()`, `g_pExoBase`, and `g_pExoSound` are non-null; StrRefs outside 0x87..0x8a bypass the switch and still invoke the trailing slider volume update. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen note: keeping `(nValue * 100) / 100` reproduces the exact signed multiply-by-100 and magic-reciprocal `0x51eb851f` (`sar edx, 5`) division, and scoping `CExoStr sVal(nPercent)` with local `CTlkTable* pTlk = g_pExoBase->m_pTlkTable` destroys `sVal` immediately before `SetStrRef` while allocating `g_pExoBase` into EAX, `&sVal` into EDX, and `g_aAudioOptionStrRefs[nIndex]` into EAX for a 100.00% byte-identical match.
 */

#include "je_common.h"

class CExoStr {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nAllocTag;

    CExoStr(int nValue);
    ~CExoStr();
};

class CTlkTable {
public:
    void SetCustomToken(int nToken, const CExoStr& sValue);
};

class CExoBase {
public:
    uint8_t m_pad00[0x10];
    CTlkTable* m_pTlkTable; // +0x10
};

class CGuiLabelText {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nLanguageId;
    int m_nStrRef; // +0x0c

    void SetStrRef(int nStrRef);
};

class CGuiControl {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16();
    virtual CGuiControl* GetTextControl(); // +0x44 (slot 17)
    virtual void V18(); virtual void V19();
    virtual void UpdateSlider(); // +0x50 (slot 20)

    uint8_t m_pad04[0x1b4];
    CGuiLabelText m_cLabelText; // +0x1b8 (m_nStrRef at +0x1c4)
};

class CGuiListBox {
public:
    CGuiControl* GetItem(int nIndex);
};

class CExoSound {
public:
    void SetSoundFXVolume(float fVolume);
    void SetSliderVolume(float fVolume);
    void SetMusicVolume(float fVolume);
    void SetVoiceVolume(float fVolume);
};

extern CExoBase* g_pExoBase;
extern CExoSound* g_pExoSound;
extern int g_aAudioOptionStrRefs[];

class CPanelOptionsAudio {
public:
    uint8_t m_pad000[0x2c4];
    CGuiListBox m_listOptions; // +0x2c4
    uint8_t m_pad2c5[0x51d];
    int16_t m_nSelectedIndex;  // +0x7e2

    void OnScrollVal(CGuiControl* pControl, int nValue);
};

void CPanelOptionsAudio::OnScrollVal(CGuiControl* pControl, int nValue) {
    pControl->UpdateSlider();

    int nIndex = m_nSelectedIndex;
    int nPercent = (nValue * 100) / 100;

    CGuiControl* pItem = m_listOptions.GetItem(nIndex);
    CGuiControl* pLabel = pItem->GetTextControl();

    {
        CExoStr sVal(nPercent);
        CTlkTable* pTlk = g_pExoBase->m_pTlkTable;
        pTlk->SetCustomToken(0, sVal);
    }

    pLabel->m_cLabelText.SetStrRef(g_aAudioOptionStrRefs[nIndex]);

    switch (pLabel->m_cLabelText.m_nStrRef) {
    case 0x87:
        g_pExoSound->SetSoundFXVolume((float)nValue * 0.01f);
        break;
    case 0x88:
        g_pExoSound->SetSliderVolume((float)nValue * 0.01f);
        break;
    case 0x89:
        g_pExoSound->SetMusicVolume((float)nValue * 0.01f);
        break;
    case 0x8a:
        g_pExoSound->SetVoiceVolume((float)nValue * 0.01f);
        break;
    }

    g_pExoSound->SetSliderVolume((float)nValue * 0.01f);
}
