// Function: je_ui_0052c510
// Address:  0x0052c510 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:09:46.749Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052c510
/*
 * Notes:
 * Linear lookup helper CGuiMenuManager::FindMenuEntryIndex in UI_GUI_Menus.cpp that searches a fixed-stride global GUI menu descriptor table for a matching entry identifier and returns its array index (or -1 if not found).
 * 
 * Parameters & Global Data:
 * - `nEntryId` (stack arg `[esp+4]`, callee-cleaned `ret 0x4`): 32-bit integer entry identifier to locate (for example, caller `0x0052c550` queries `0xc0`).
 * - `g_nGuiMenuEntryCount` (global `int` at `0x0075b650`, initialized to `9`): active number of entries in the menu table.
 * - `g_aGuiMenuEntries` (global array at `0x0075b658`, stride `0x30` / 48 bytes per `CGuiMenuEntry`):
 *   - `+0x00`: `m_nEntryId` (`int`, first entry initialized to `0x133a`).
 *   - `+0x28`: `m_pEntryData` (pointer dereferenced by caller `0x0052c550` at `index * 0x30 + 0x75b680`).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nIndex = -1` and reads `g_nGuiMenuEntryCount` into `ESI`.
 * 2. If `g_nGuiMenuEntryCount <= 0`, returns `-1` immediately without saving `EDI` or loading `nEntryId`.
 * 3. Iterates `i` from `0` to `g_nGuiMenuEntryCount - 1`, advancing a base pointer by `0x30` bytes per iteration and comparing `m_nEntryId == nEntryId`.
 * 4. On the first match, sets `nIndex = i` and breaks out of the loop; otherwise returns `-1`. Pure read-only lookup with no side effects.
 * 
 * Compiler Codegen:
 * - Compiled with MSVC 7.1 `/O2 /G7`, emitting `or eax, 0xffffffff` before the entry count guard, `lea ebx, [ebx+0x0]` loop alignment, `add ecx, 0x1` instead of `inc ecx`, and two separate `ret 0x4` epilogues for the miss and hit exits.
 */

#include "je_common.h"

struct CGuiMenuEntry {
    int m_nEntryId;
    unsigned char m_pad04[0x24];
    void* m_pEntryData;
    unsigned char m_pad2C[0x04];
};

extern int g_nGuiMenuEntryCount;
extern CGuiMenuEntry g_aGuiMenuEntries[9];

class CGuiMenuManager {
public:
    int FindMenuEntryIndex(int nEntryId);
};

int CGuiMenuManager::FindMenuEntryIndex(int nEntryId) {
    int nIndex = -1;
    for (int i = 0; i < g_nGuiMenuEntryCount; ++i) {
        if (g_aGuiMenuEntries[i].m_nEntryId == nEntryId) {
            nIndex = i;
            break;
        }
    }
    return nIndex;
}
