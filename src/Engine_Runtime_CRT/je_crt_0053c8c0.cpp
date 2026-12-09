// Function: je_crt_0053c8c0
// Address:  0x0053c8c0 (723 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:14:03.087Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c8c0
/*
 * Notes:
 * CGuiCharCreateScreen::OpenCustomizeScreen (0x0053c8c0, 723 B) finalizes character naming on the creation screen and transfers either custom override stats or the selected preset's default stats into GUI screen 0x46 (character customization).
 * 
 * Parameters & layout:
 * - this (ECX): CGuiCharCreateScreen with m_nSelectedIndex (+0xd8), m_sCharacterName (+0xdc), m_nDifficulty (+0x36f0), CCustomStatOverride* m_pCustomStats (+0x40d0), and CExoArrayList<CCharacterPresetData*> m_aPresets (+0x40e4, pointers at +0x40ec).
 * - pName ([esp+0x4]): pointer to the entered CExoString name copied into m_sCharacterName via CExoString::operator= (0x00653700).
 * - CCustomStatOverride fields: m_nBody (+0x00), m_nSpirit (+0x04), m_nMind (+0x08), m_nPoints (+0x0c), m_nStyle (+0x10).
 * - CCharacterPresetData fields: m_nPresetId (+0x18), m_nGender (uint8 at +0x1c), m_nStyle (+0x2c), m_nPoints (+0x34), m_nBody (+0x38), m_nSpirit (+0x3c), m_nMind (+0x40).
 * 
 * Algorithm & side effects:
 * - If g_pGuiAppManager->m_pGuiManager->m_pActiveDialog (+0x54) is non-null, closes it via virtual slot 17 (+0x44) with arg 0 and clears the pointer.
 * - Copies pName, shows screen 0x46 (0x005653b0), and fetches it (0x0055d9f0). If found, sets the name (0x0053f490), resolves five attributes from m_pCustomStats or m_aPresets[m_nSelectedIndex], writes m_nPresetId (+0x4560) and zero-extended m_nGender (+0x4564), invokes SetBody/SetSpirit/SetMind/SetStyleAndPoints/SetDifficulty, sets m_bHasOverrideStats (+0x4568), and calls RefreshDisplay (0x00540b10).
 * 
 * Codegen:
 * - Force-inlining CExoArrayList::operator[] (exobase.h line 0x72b assert) with five local ternary variables reproduces all seven bounds checks, the 0x0c stack frame, lazy EBP push, and exact instruction order.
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

class CGuiDialog {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void Close(int bImmediate);
};

class CGuiCustomizeScreen {
public:
    unsigned char m_pad0000[0x4560];
    int m_nPresetId;
    int m_nGender;
    int m_bHasOverrideStats;

    void SetCharacterName(const CExoString* pName);
    void SetBody(int nBody);
    void SetSpirit(int nSpirit);
    void SetMind(int nMind);
    void SetStyleAndPoints(int nStyle, int nPoints);
    void SetDifficulty(int nDifficulty);
    void RefreshDisplay();
};

class CGuiManager {
public:
    unsigned char m_pad00[0x54];
    CGuiDialog* m_pActiveDialog;

    void ShowScreen(int nScreenId, int bParam);
    CGuiCustomizeScreen* GetScreen(int nScreenId);
};

class CGuiAppManager {
public:
    unsigned char m_pad00[0xB4];
    CGuiManager* m_pGuiManager;
};

extern CExoBase* g_pExoBase;
extern CGuiAppManager* g_pGuiAppManager;

class CExoNameString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    CExoNameString& operator=(const CExoNameString& rhs);
};

struct CCustomStatOverride {
    int m_nBody;
    int m_nSpirit;
    int m_nMind;
    int m_nPoints;
    int m_nStyle;
};

struct CCharacterPresetData {
    unsigned char m_pad00[0x18];
    int m_nPresetId;
    unsigned char m_nGender;
    unsigned char m_pad1D[0x0F];
    int m_nStyle;
    unsigned char m_pad30[0x04];
    int m_nPoints;
    int m_nBody;
    int m_nSpirit;
    int m_nMind;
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

class CGuiCharCreateScreen {
public:
    unsigned char m_pad0000[0xD8];
    int m_nSelectedIndex;
    CExoNameString m_sCharacterName;
    unsigned char m_pad00E4[0x360C];
    int m_nDifficulty;
    unsigned char m_pad36F4[0x9DC];
    CCustomStatOverride* m_pCustomStats;
    unsigned char m_pad40D4[0x10];
    CExoArrayList<CCharacterPresetData*> m_aPresets;

    void OpenCustomizeScreen(const CExoNameString* pName);
};

void CGuiCharCreateScreen::OpenCustomizeScreen(const CExoNameString* pName) {
    CGuiManager* pGuiMgr = g_pGuiAppManager->m_pGuiManager;
    if (pGuiMgr->m_pActiveDialog != 0) {
        pGuiMgr->m_pActiveDialog->Close(0);
        pGuiMgr->m_pActiveDialog = 0;
    }

    m_sCharacterName = *pName;
    g_pGuiAppManager->m_pGuiManager->ShowScreen(0x46, 0);
    CGuiCustomizeScreen* pCustomize = g_pGuiAppManager->m_pGuiManager->GetScreen(0x46);
    if (pCustomize != 0) {
        pCustomize->SetCharacterName((const CExoString*)&m_sCharacterName);

        int nBody = (m_pCustomStats != 0) ? m_pCustomStats->m_nBody : m_aPresets[m_nSelectedIndex]->m_nBody;
        int nSpirit = (m_pCustomStats != 0) ? m_pCustomStats->m_nSpirit : m_aPresets[m_nSelectedIndex]->m_nSpirit;
        int nMind = (m_pCustomStats != 0) ? m_pCustomStats->m_nMind : m_aPresets[m_nSelectedIndex]->m_nMind;
        int nStyle = (m_pCustomStats != 0) ? m_pCustomStats->m_nStyle : m_aPresets[m_nSelectedIndex]->m_nStyle;
        int nPoints = (m_pCustomStats != 0) ? m_pCustomStats->m_nPoints : m_aPresets[m_nSelectedIndex]->m_nPoints;

        pCustomize->m_nPresetId = m_aPresets[m_nSelectedIndex]->m_nPresetId;
        pCustomize->m_nGender = m_aPresets[m_nSelectedIndex]->m_nGender;

        pCustomize->SetBody(nBody);
        pCustomize->SetSpirit(nSpirit);
        pCustomize->SetMind(nMind);
        pCustomize->SetStyleAndPoints(nStyle, nPoints);
        pCustomize->SetDifficulty(m_nDifficulty);
        pCustomize->m_bHasOverrideStats = (m_pCustomStats != 0);
        pCustomize->RefreshDisplay();
    }
}
