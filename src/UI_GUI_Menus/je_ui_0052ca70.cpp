// Function: je_ui_0052ca70
// Address:  0x0052ca70 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:37:13.360Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052ca70
/*
 * Notes:
 * CGuiScreenSwitcher::SelectModeByKey locates a GUI screen mode entry matching nModeKey in the global g_aScreenModes table (0x30-byte entries, count in g_nScreenModeCount) and transitions the active screen state accordingly. Key member offsets on CGuiScreenSwitcher are m_nSelectedMode (+0xd4), m_pSubPanel (+0xe0), and m_bDeferSwitch (+0xf4), with ActivateScreen at vtable slot 2 (+0x08).
 * 
 * It linearly scans g_aScreenModes[0..g_nScreenModeCount-1] comparing m_nModeKey (+0x04) against nModeKey, storing the first matching index in nFound (default -1). If m_bDeferSwitch is nonzero, it simply updates g_nActiveScreenMode to nFound without triggering transitions. Otherwise, if nFound >= 0 and differs from g_nActiveScreenMode, it calls CloseCurrentMode(g_nActiveScreenMode), assigns g_nActiveScreenMode = nFound, calls PrepareNewMode(), invokes virtual ActivateScreen(g_aScreenModes[g_nActiveScreenMode].m_nScreenId, 0), and refreshes m_pSubPanel if non-null. On all paths, it finishes by syncing m_nSelectedMode = g_nActiveScreenMode. Expressing the deferred-switch branch as an if/else-if with a single trailing m_nSelectedMode assignment causes MSVC 7.1 to tail-duplicate the exact four epilogue blocks with matching register choices.
 */

struct SGuiScreenEntry {
    int m_nScreenId;
    int m_nModeKey;
    unsigned char m_pad08[0x28];
};

extern int g_nScreenModeCount;
extern SGuiScreenEntry g_aScreenModes[];
extern int g_nActiveScreenMode;

class CGuiScreenSwitcher {
public:
    unsigned char m_pad04[0xd0];
    int m_nSelectedMode;
    unsigned char m_padD8[0x8];
    void* m_pSubPanel;
    unsigned char m_padE4[0x10];
    int m_bDeferSwitch;

    virtual void VFunc0();
    virtual void VFunc1();
    virtual void ActivateScreen(int nScreenId, int nFlags);

    void CloseCurrentMode(int nModeIndex);
    void PrepareNewMode();
    void RefreshSubPanel(void* pPanel);

    void SelectModeByKey(int nModeKey);
};

void CGuiScreenSwitcher::SelectModeByKey(int nModeKey) {
    int nFound = -1;
    for (int i = 0; i < g_nScreenModeCount; ++i) {
        if (g_aScreenModes[i].m_nModeKey == nModeKey) {
            nFound = i;
            break;
        }
    }

    if (m_bDeferSwitch) {
        g_nActiveScreenMode = nFound;
    } else if (nFound >= 0 && nFound != g_nActiveScreenMode) {
        CloseCurrentMode(g_nActiveScreenMode);
        g_nActiveScreenMode = nFound;
        PrepareNewMode();
        ActivateScreen(g_aScreenModes[g_nActiveScreenMode].m_nScreenId, 0);
        if (m_pSubPanel) {
            RefreshSubPanel(m_pSubPanel);
        }
    }

    m_nSelectedMode = g_nActiveScreenMode;
}
