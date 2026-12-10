// Function: je_crt_00511300
// Address:  0x00511300 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:04:11.992Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00511300
/*
 * Notes:
 * CGuiPanel::ClearPanel removes all child widget entries from the panel's list, optionally stops two UI audio channels, and resets the active selection field to zero.
 * 
 * Parameters: bool bSkipAudio (1-byte boolean flag at [esp+0xC]; when false/0, audio channels 1 and 2 are stopped; ret 4).
 * 
 * Key globals and fields: CGuiPanel::m_aWidgets (+0xC, list with element count at +0xC and RemoveAt(int) method) and m_nActiveSelection (+0x18). Audio playback control lives on g_pAppManager->m_cSoundSystem (+0xDC).
 * 
 * Algorithm: Loops while m_aWidgets.m_nCount != 0, repeatedly calling m_aWidgets.RemoveAt(m_aWidgets.m_nCount - 1) to pop elements from the tail. If !bSkipAudio, invokes StopChannel(1, 0, 600000, -1) and StopChannel(2, 0, 600000, -1) on g_pAppManager->m_cSoundSystem. Finally clears m_nActiveSelection = 0.
 * 
 * Compiler codegen details: MSVC 7.1 (/O2 /G7) caches &m_aWidgets in esi, aligns the removal loop with lea ecx, [ecx+0], and uses sub eax, 1 for the tail index.
 */

class CSoundSystem {
public:
    void StopChannel(int nChannel, int nFlags, int nFadeMs, int nHandle);
};

class CAppManager {
public:
    int m_nPad0[55];
    CSoundSystem m_cSoundSystem;
};

extern CAppManager* g_pAppManager;

class CWidgetList {
public:
    int m_nCount;
    int m_nCapacity;
    void** m_pElements;

    void RemoveAt(int nIndex);
};

class CGuiPanel {
public:
    int m_nPad0[3];
    CWidgetList m_aWidgets;
    int m_nActiveSelection;

    void ClearPanel(bool bSkipAudio);
};

void CGuiPanel::ClearPanel(bool bSkipAudio) {
    while (m_aWidgets.m_nCount != 0) {
        m_aWidgets.RemoveAt(m_aWidgets.m_nCount - 1);
    }
    if (!bSkipAudio) {
        g_pAppManager->m_cSoundSystem.StopChannel(1, 0, 600000, -1);
        g_pAppManager->m_cSoundSystem.StopChannel(2, 0, 600000, -1);
    }
    m_nActiveSelection = 0;
}
