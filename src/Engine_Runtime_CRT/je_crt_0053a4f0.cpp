// Function: je_crt_0053a4f0
// Address:  0x0053a4f0 (519 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:12:48.044Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053a4f0
/*
 * Notes:
 * CGuiCharSelectScreen::OnPreviousButton (0x0053a4f0, 519 B) handles the Previous/Left navigation event on the Jade Empire character selection GUI screen, mirroring OnNextButton (0x0053a700) in reverse direction.
 * 
 * Parameters & layout:
 * - this (ECX): CGuiCharSelectScreen with m_nScreenMode (+0xd4), m_nPreviousCharIndex (+0x16cc), embedded CCharacterStatPanel m_statPanel (+0x3ffc), CPreviewModel* m_pPreviewModel (+0x5bfc), m_nCurrentSlot (+0x5c04), m_nCurrentCharIndex (+0x5c24), and CExoArrayList<CCharacterPresetEntry> m_aCharacters (+0x5c40, 0x24-byte entries containing m_nStatId +0x00, m_nAppearanceId +0x04, and voice resref at +0x18).
 * - pControl ([esp+0x4]): unused GUI control pointer; nEventType ([esp+0x8]): directional event code (only processed when == -1).
 * 
 * Algorithm & side effects:
 * - Switches on m_nScreenMode: mode 0 plays UI sound 4 via g_pGuiAppManager->m_pAudio (0x0051bf00) and invokes SelectPresetSlot(m_nCurrentSlot, -1) (0x005381f0).
 * - Mode 1 plays UI sound 4, stores m_nPreviousCharIndex, decrements m_nCurrentCharIndex, and wraps it into [0, m_aCharacters.m_nNum - 1] via additive/subtractive loops when non-empty.
 * - Refreshes m_statPanel (0x005292f0) and appearance preview (0x00538660). If m_pPreviewModel is non-null, calls virtual PlayAnimation("exit", 1.0f, 1, 0, -1.0f, 0) (vtable +0x18) and plays the voice sample with wait flag 1; otherwise plays with flag 0 and invokes ShowSelectedCharacter (0x00538ac0).
 * 
 * Codegen:
 * - Force-inlining CExoArrayList::operator[] (exobase.h line 0x72b assert) and keeping the wrap loops inline matches all 143 instructions byte-for-byte.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

class CGuiAudio {
public:
    void PlaySoundEffect(char nSoundId);
};

class CGuiAppManager {
public:
    unsigned char m_pad00[0xB4];
    CGuiAudio* m_pAudio;
};

class CCharacterVoiceManager {
public:
    void PlayVoiceSample(void* pResRef, int bWait, int nParam2, int nParam3);
};

extern CExoBase* g_pExoBase;
extern CGuiAppManager* g_pGuiAppManager;
extern CCharacterVoiceManager* g_pVoiceManager;

struct CCharacterPresetEntry {
    int m_nStatId;
    int m_nAppearanceId;
    unsigned char m_pad08[0x10];
    CExoString m_sVoiceResRef;
    int m_nVoiceFlags;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    __forceinline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

class CCharacterStatPanel {
public:
    void SetCharacterId(int nStatId);
};

class CPreviewModel {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void PlayAnimation(const char* sAnimName, float fSpeed, int bLoop, int nFlags, float fBlend, int nLayer);
};

class CGuiCharSelectScreen {
public:
    unsigned char m_pad0000[0xD4];
    int m_nScreenMode;
    unsigned char m_pad00D8[0x15F4];
    int m_nPreviousCharIndex;
    unsigned char m_pad16D0[0x292C];
    CCharacterStatPanel m_statPanel;
    unsigned char m_pad3FFD[0x1BFF];
    CPreviewModel* m_pPreviewModel;
    unsigned char m_pad5C00[0x04];
    int m_nCurrentSlot;
    unsigned char m_pad5C08[0x1C];
    int m_nCurrentCharIndex;
    unsigned char m_pad5C28[0x18];
    CExoArrayList<CCharacterPresetEntry> m_aCharacters;

    void SelectPresetSlot(int nSlot, int nDirection);
    void UpdateCharacterPreview(int nAppearanceId);
    void ShowSelectedCharacter();

    void OnPreviousButton(void* pControl, int nEventType);
};

void CGuiCharSelectScreen::OnPreviousButton(void* pControl, int nEventType) {
    if (nEventType != -1) {
        return;
    }
    switch (m_nScreenMode) {
        case 0:
            g_pGuiAppManager->m_pAudio->PlaySoundEffect(4);
            SelectPresetSlot(m_nCurrentSlot, -1);
            break;
        case 1:
            g_pGuiAppManager->m_pAudio->PlaySoundEffect(4);
            m_nPreviousCharIndex = m_nCurrentCharIndex;
            m_nCurrentCharIndex--;
            {
                int nMax = m_aCharacters.m_nNum - 1;
                if (nMax != -1) {
                    while (m_nCurrentCharIndex < 0) {
                        m_nCurrentCharIndex += nMax + 1;
                    }
                    while (m_nCurrentCharIndex > nMax) {
                        m_nCurrentCharIndex -= nMax + 1;
                    }
                }
            }
            m_statPanel.SetCharacterId(m_aCharacters[m_nCurrentCharIndex].m_nStatId);
            UpdateCharacterPreview(m_aCharacters[m_nCurrentCharIndex].m_nAppearanceId);
            if (m_pPreviewModel != 0) {
                m_pPreviewModel->PlayAnimation("exit", 1.0f, 1, 0, -1.0f, 0);
                g_pVoiceManager->PlayVoiceSample(&m_aCharacters[m_nCurrentCharIndex].m_sVoiceResRef, 1, 0, 1);
            } else {
                g_pVoiceManager->PlayVoiceSample(&m_aCharacters[m_nCurrentCharIndex].m_sVoiceResRef, 0, 0, 1);
                ShowSelectedCharacter();
            }
            break;
    }
}
