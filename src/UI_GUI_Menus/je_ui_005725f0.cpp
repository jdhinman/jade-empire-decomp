// Function: je_ui_005725f0
// Address:  0x005725f0 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:38:42.158Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005725f0
/*
 * Notes:
 * CGuiGameplayOptions::ApplyOptions commits all gameplay option UI selections into the global game settings and active world state. On CGuiGameplayOptions, m_RowList (+0xef0) and m_ValueList (+0x143c) are parallel list boxes of length m_nOptionCount (+0x192c), and m_bAllowGrandMaster (+0x1d70) gates whether Grand Master difficulty (value 3) can be applied.
 * 
 * For each index i in [0, m_nOptionCount), the method fetches the selected value from m_ValueList.GetItem(i)->m_nValue (+0x4c) and queries the option identifier via m_RowList.GetItem(i)->GetControlData()->m_nOptionId (virtual slot 17 at +0x44, field +0x1c4). It then dispatches on nOptionId:
 * - 0x9b (155, Difficulty): unless nValue == 3 and m_bAllowGrandMaster is zero, applies nValue to g_pGameApp->m_pWorld (+0xa0) if non-null and calls g_pGameApp->m_pSettings (+0xb8) SetDifficultySetting(nValue).
 * - 0x9c (156, Auto-save): writes nValue directly to g_pGameApp->m_pSettings->m_nAutoSaveOption (+0xb4).
 * - 0xa4 (164, Subtitles): calls g_pGameApp->m_pSettings->SetSubtitlesSetting(nValue).
 * 
 * Binding pEntry and pRow into local pointers reproduces MSVC 7.1's exact callee-saved register assignment (esi for loop index, edi for option value) under /G7.
 */

struct SOptionValueEntry {
    unsigned char m_pad00[0x4c];
    int m_nValue;
};

struct SOptionControlData {
    unsigned char m_pad00[0x1c4];
    int m_nOptionId;
};

class CGuiOptionRow {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16();
    virtual SOptionControlData* GetControlData();
};

class CGuiOptionValueList {
public:
    SOptionValueEntry* GetItem(int nIndex);
};

class CGuiOptionRowList {
public:
    CGuiOptionRow* GetItem(int nIndex);
};

class CGameWorld {
public:
    void SetDifficultyLevel(int nDifficulty);
};

class CGameSettings {
public:
    unsigned char m_pad00[0xb4];
    int m_nAutoSaveOption;

    void SetDifficultySetting(int nDifficulty);
    void SetSubtitlesSetting(int nValue);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pWorld;
    unsigned char m_padA4[0x14];
    CGameSettings* m_pSettings;
};

extern CGameApp* g_pGameApp;

class CGuiGameplayOptions {
public:
    unsigned char m_pad00[0xef0];
    CGuiOptionRowList m_RowList;
    unsigned char m_padEF1[0x54b];
    CGuiOptionValueList m_ValueList;
    unsigned char m_pad143d[0x4ef];
    int m_nOptionCount;
    unsigned char m_pad1930[0x440];
    int m_bAllowGrandMaster;

    void ApplyOptions();
};

void CGuiGameplayOptions::ApplyOptions() {
    for (int i = 0; i < m_nOptionCount; ++i) {
        SOptionValueEntry* pEntry = m_ValueList.GetItem(i);
        int nValue = pEntry->m_nValue;
        CGuiOptionRow* pRow = m_RowList.GetItem(i);
        int nOptionId = pRow->GetControlData()->m_nOptionId;

        switch (nOptionId) {
        case 0x9b:
            if (nValue != 3 || m_bAllowGrandMaster) {
                if (g_pGameApp->m_pWorld) {
                    g_pGameApp->m_pWorld->SetDifficultyLevel(nValue);
                }
                g_pGameApp->m_pSettings->SetDifficultySetting(nValue);
            }
            break;
        case 0x9c:
            g_pGameApp->m_pSettings->m_nAutoSaveOption = nValue;
            break;
        case 0xa4:
            g_pGameApp->m_pSettings->SetSubtitlesSetting(nValue);
            break;
        }
    }
}
