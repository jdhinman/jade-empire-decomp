// Function: je_ui_0051bf00
// Address:  0x0051bf00 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:51:39.551Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051bf00
/*
 * Notes:
 * Plays a UI sound effect associated with a GUI panel or control by index (`CGuiPanel::PlaySoundByIndex` in `UI_GUI_Menus.cpp`).
 * 
 * Parameters & Layout:
 * - `this` (`CGuiPanel*`, in `ecx`): GUI element holding `m_pSoundEntries` (`CGuiSoundEntry*` at `+0x48`, 12-byte entries starting with a `CExoString` sound name) and `m_nNumSoundEntries` (`signed char` at `+0x4c`).
 * - `nIndex` (`signed char`, `[esp+0x4]`): zero-based index into `m_pSoundEntries`.
 * - `g_pGuiSoundManager` (`CGuiSoundManager*` at `0x76c92c`): global sound manager singleton.
 * 
 * Algorithm & Side Effects:
 * - Checks `nIndex >= 0 && nIndex < m_nNumSoundEntries`; out-of-range indices return immediately.
 * - Computes `&m_pSoundEntries[nIndex]` (12-byte stride) and calls `g_pGuiSoundManager->PlaySound(pEntry, -1)` (`0x66f2f0`), which verifies a non-empty sound name and active audio device (`+0x260`) before playback on default channel `-1`.
 * 
 * Edge Cases & Invariants:
 * - Negative indices (e.g., `-1` for none) and indices `>= m_nNumSoundEntries` are safely ignored.
 * - Assumes `m_pSoundEntries` and `g_pGuiSoundManager` are non-null when `m_nNumSoundEntries > 0`.
 * 
 * Codegen Notes:
 * - `signed char` types reproduce `test al, al; jl`, `cmp al, [ecx+0x4c]; jge`, `movsx eax, al`, and `lea eax, [eax+eax*2]; lea edx, [ecx+eax*4]` under MSVC 7.1 `/O2`.
 */

#include "je_common.h"

struct CGuiSoundEntry {
    CExoString m_sSoundName;
    int m_nReserved;
};

class CGuiSoundManager {
public:
    int PlaySound(const CGuiSoundEntry* pEntry, int nChannel);
};

extern CGuiSoundManager* g_pGuiSoundManager;

class CGuiPanel {
public:
    unsigned char m_pad00[0x48];
    CGuiSoundEntry* m_pSoundEntries;
    signed char m_nNumSoundEntries;

    void PlaySoundByIndex(signed char nIndex);
};

void CGuiPanel::PlaySoundByIndex(signed char nIndex)
{
    if (nIndex >= 0 && nIndex < m_nNumSoundEntries)
    {
        g_pGuiSoundManager->PlaySound(&m_pSoundEntries[nIndex], -1);
    }
}
