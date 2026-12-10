// Function: je_ui_005714b0
// Address:  0x005714b0 (325 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:24:12.683Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005714b0
/*
 * Notes:
 * CVideoOptionsMenu::SaveVideoSettings (UI_GUI_Menus.cpp, 0x005714B0) commits the user's video option checkboxes to g_pAppManager->m_pSettings and persists the current hardware gamma value to the "Render" / "Brightness" INI setting.
 * 
 * Parameters (__thiscall, 0 stack args):
 * - this (ECX): CVideoOptionsMenu containing m_checkList (+0x2C4), m_nOptionCount (+0x7B4), m_rowList (+0x810), and m_nBrightnessMax (+0xE04).
 * 
 * Algorithm and side effects:
 * 1. Loops i = 0..m_nOptionCount - 1, querying each checkbox toggle state (m_checkList.GetItem(i)->GetCheckState()->m_nStateFlags & 1, vtable +0x4C, field +0x2C8) and option ID (m_rowList.GetItem(i)->GetRowData()->m_nOptionId, vtable +0x44, field +0x1C4).
 * 2. Writes option ID 0x8F to g_pAppManager->m_pSettings->m_bOptionA4 (+0xB8 -> +0xA4) and option ID 0x90 to m_bOptionA8 (+0xA8).
 * 3. Reads hardware gamma via GetHardwareGamma() (0x005D4E50) and stores it into m_pSettings->m_fGamma (+0xAC).
 * 4. Maps gamma piecewise onto the [0, m_nBrightnessMax] slider range: for fGamma < 1.0 (double comparison), maps [0.1, 1.0] linearly onto [0, fMaxSteps * 0.5]; for fGamma >= 1.0, maps [1.0, 3.0] onto [fMaxSteps * 0.5, fMaxSteps].
 * 5. Inverts and truncates to integer `(int)(fMaxSteps - fMapped)` and calls WriteIniInt("Render", "Brightness", nBrightness, 0) (0x00597EF0).
 * 
 * Codegen notes:
 * Caching CGameSettings* pSettings before calling GetHardwareGamma preserves ESI across the call and matches prologue push/pop ordering. Keeping intermediate locals fNorm, fHalf, and fScaled prevents MSVC 7.1 from factoring fHalf + fScaled or hoisting fMaxSteps * 0.5f above the branch, achieving a 100% match.
 */

class CGameSettings {
public:
    uint32_t m_pad00[0xA4 / 4];
    int m_bOptionA4;    // 0xA4
    int m_bOptionA8;    // 0xA8
    float m_fGamma;     // 0xAC
};

class CAppManager {
public:
    uint32_t m_pad00[0xB8 / 4];
    CGameSettings* m_pSettings; // 0xB8
};

extern CAppManager* g_pAppManager;
extern float __cdecl GetHardwareGamma();
extern void __cdecl WriteIniInt(const char* szSection, const char* szKey, int nValue, int nUnused);

class CCheckBoxState {
public:
    uint32_t m_pad00[0x2C8 / 4];
    uint32_t m_nStateFlags; // 0x2C8
};

class COptionRowData {
public:
    uint32_t m_pad00[0x1C4 / 4];
    int m_nOptionId; // 0x1C4
};

class CGuiListItem {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual COptionRowData* GetRowData();     // +0x44 (slot 17)
    virtual void Unused18();
    virtual CCheckBoxState* GetCheckState();  // +0x4C (slot 19)
};

class CGuiControlList {
public:
    CGuiListItem* GetItem(int nIndex);
};

class CVideoOptionsMenu {
public:
    uint32_t m_pad00[0x2C4 / 4];
    CGuiControlList m_checkList;    // 0x2C4
    uint32_t m_pad2C8[(0x7B4 - 0x2C8) / 4];
    int m_nOptionCount;             // 0x7B4
    uint32_t m_pad7B8[(0x810 - 0x7B8) / 4];
    CGuiControlList m_rowList;      // 0x810
    uint32_t m_pad814[(0xE04 - 0x814) / 4];
    int m_nBrightnessMax;           // 0xE04

    void SaveVideoSettings();
};

void CVideoOptionsMenu::SaveVideoSettings()
{
    for (int i = 0; i < m_nOptionCount; ++i) {
        int bChecked = m_checkList.GetItem(i)->GetCheckState()->m_nStateFlags & 1;
        int nOptionId = m_rowList.GetItem(i)->GetRowData()->m_nOptionId;
        switch (nOptionId) {
        case 0x8F:
            g_pAppManager->m_pSettings->m_bOptionA4 = bChecked;
            break;
        case 0x90:
            g_pAppManager->m_pSettings->m_bOptionA8 = bChecked;
            break;
        }
    }

    CGameSettings* pSettings = g_pAppManager->m_pSettings;
    pSettings->m_fGamma = GetHardwareGamma();
    float fGamma = g_pAppManager->m_pSettings->m_fGamma;
    float fMaxSteps = (float)m_nBrightnessMax;
    float fMapped;
    if (fGamma < 1.0) {
        float fNorm = (fGamma - 0.1f) / 0.9f;
        fMapped = fNorm * (fMaxSteps * 0.5f);
    } else {
        float fHalf = fMaxSteps * 0.5f;
        float fScaled = ((fGamma - 1.0f) * 0.5f) * fHalf;
        fMapped = fScaled + fHalf;
    }

    int nBrightness = (int)(fMaxSteps - fMapped);
    WriteIniInt("Render", "Brightness", nBrightness, 0);
}
