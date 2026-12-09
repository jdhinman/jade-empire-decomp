// Function: je_ui_0056acd0
// Address:  0x0056acd0 (226 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:09:01.046Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0056acd0
/*
 * Notes:
 * Populates the global main-menu options list (UI_GUI_Menus.cpp) with localized string-reference pairs for either the restricted demo/special menu mode or the standard full-game main menu.
 * 
 * Parameters and Globals:
 * - Takes no arguments (__cdecl) and returns void.
 * - g_bSpecialMenuMode (32-bit global flag at 0x0076c590): non-zero selects the compact 3-entry special/demo menu; zero selects the full 6-entry main menu.
 * - g_aMenuOptions (global CExoArrayList<CMenuOptionEntry> at 0x0076cc64): 12-byte Aurora dynamic array header { int m_nNum (+0x0), int m_nArraySize (+0x4), CMenuOptionEntry* m_pElement (+0x8) }. Each CMenuOptionEntry is 8 bytes: { int m_nLabelStrRef (+0x0), int m_nDescStrRef (+0x4) }.
 * 
 * Algorithm and Side Effects:
 * - Resets g_aMenuOptions.m_nNum = 0 (retaining allocated backing storage) and reuses a single 8-byte stack struct entry passed by const reference to CExoArrayList<CMenuOptionEntry>::Add (0x0056a3b0).
 * - When g_bSpecialMenuMode != 0, appends three entries: (0x6f, 0x61c), (0x1d016, 0x1d017), and (0x1b869, 0x6700).
 * - When g_bSpecialMenuMode == 0, appends six entries: (0x6f, 0x61c), (0x70, 0x61f), (0x72, 0x620), (0x74, 0x836), (0x3d5d, 0x81bc), and (0x1b869, 0x6700).
 * 
 * Compiler Codegen Notes:
 * - Writing the full entry list independently in both the if and else branches causes MSVC 7.1 (/O2) to head-hoist the common first-entry setup (lea eax, [esp]; mov ecx, &g_aMenuOptions; store 0x61c/0x6f; push eax) above je while keeping the two call sites separate, and simultaneously tail-merge both the second-to-last Add(entry) and the final (0x1b869, 0x6700) Add(entry) after the branch join.
 */

struct CMenuOptionEntry {
    int m_nLabelStrRef;
    int m_nDescStrRef;
};

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    void Add(const T& rElem);
};

extern int g_bSpecialMenuMode;
extern CExoArrayList<CMenuOptionEntry> g_aMenuOptions;

void PopulateMainMenuOptions()
{
    g_aMenuOptions.m_nNum = 0;

    CMenuOptionEntry entry;
    if (g_bSpecialMenuMode != 0) {
        entry.m_nLabelStrRef = 0x6f;
        entry.m_nDescStrRef = 0x61c;
        g_aMenuOptions.Add(entry);

        entry.m_nLabelStrRef = 0x1d016;
        entry.m_nDescStrRef = 0x1d017;
        g_aMenuOptions.Add(entry);

        entry.m_nLabelStrRef = 0x1b869;
        entry.m_nDescStrRef = 0x6700;
        g_aMenuOptions.Add(entry);
    } else {
        entry.m_nLabelStrRef = 0x6f;
        entry.m_nDescStrRef = 0x61c;
        g_aMenuOptions.Add(entry);

        entry.m_nLabelStrRef = 0x70;
        entry.m_nDescStrRef = 0x61f;
        g_aMenuOptions.Add(entry);

        entry.m_nLabelStrRef = 0x72;
        entry.m_nDescStrRef = 0x620;
        g_aMenuOptions.Add(entry);

        entry.m_nLabelStrRef = 0x74;
        entry.m_nDescStrRef = 0x836;
        g_aMenuOptions.Add(entry);

        entry.m_nLabelStrRef = 0x3d5d;
        entry.m_nDescStrRef = 0x81bc;
        g_aMenuOptions.Add(entry);

        entry.m_nLabelStrRef = 0x1b869;
        entry.m_nDescStrRef = 0x6700;
        g_aMenuOptions.Add(entry);
    }
}
