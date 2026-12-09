// Function: je_render_00594520
// Address:  0x00594520 (197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:45:42.536Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594520
/*
 * Notes:
 * CInputKeyMapper::GetSlotKeyDisplayName (0x00594520, 197 bytes) returns the display label string for the input binding assigned to slot nSlotIndex, preferring the localized key-name table when a language override is active.
 * 
 * Parameters:
 * - this (ecx): CInputKeyMapper storing m_aBoundKeyCodes[20] (+0x2d4) and the 260-byte-stride fallback name array m_aDefaultKeyNames (+0x5f0).
 * - int nSlotIndex ([esp+0x4]): Input binding slot index in [0..19].
 * 
 * Algorithm and side effects:
 * 1. Validates 0 <= nSlotIndex < 20 and m_aBoundKeyCodes[nSlotIndex] >= 0; returns "-" (0x006e8328) if out of range or unbound.
 * 2. Checks g_nCurrentLanguageIndex (0x0075d03c): if != -1, maps nKeyCode via MapKeyCodeToIndex (0x00594190) and looks up g_aszLocalizedKeyNames[g_nCurrentLanguageIndex][nMappedIndex] (0x0075c490, 44 pointers per language row). If _stricmp("", szLocalized) (0x006b56cc) is non-zero, returns the localized string; otherwise re-maps m_aBoundKeyCodes[nSlotIndex] and returns m_aDefaultKeyNames[idx].m_szName.
 * 3. When g_nCurrentLanguageIndex == -1, maps nKeyCode directly and returns m_aDefaultKeyNames[idx].m_szName.
 * 
 * Compiler notes:
 * Defining MapKeyCodeToIndex as a same-TU __declspec(noinline) leaf lets MSVC 7.1 see that edx is unmodified across call 0x00594190, keeping g_nCurrentLanguageIndex live in edx without reloading and matching all 66 instructions at 100.00%.
 */

#include <string.h>

extern int g_nCurrentLanguageIndex;
extern const char* g_aszLocalizedKeyNames[16][44];

struct SKeyNameSlot {
    char m_szName[260];
};

class CInputKeyMapper {
public:
    unsigned char m_pad00[0x2d4];
    int m_aBoundKeyCodes[20];
    unsigned char m_pad324[0x2cc];
    SKeyNameSlot m_aDefaultKeyNames[64];

    __declspec(noinline) int MapKeyCodeToIndex(int nKeyCode);
    const char* GetSlotKeyDisplayName(int nSlotIndex);
};

__declspec(noinline) int CInputKeyMapper::MapKeyCodeToIndex(int nKeyCode) {
    if (nKeyCode >= 0x30 && nKeyCode <= 0x4f) {
        return nKeyCode - 0x24;
    }
    if (nKeyCode == 0x20) {
        return 8;
    }
    return 0;
}

const char* CInputKeyMapper::GetSlotKeyDisplayName(int nSlotIndex) {
    if (nSlotIndex < 0 || nSlotIndex >= 20) {
        return "-";
    }

    int nKeyCode = m_aBoundKeyCodes[nSlotIndex];
    if (nKeyCode < 0) {
        return "-";
    }

    if (g_nCurrentLanguageIndex != -1) {
        int nMappedIndex = MapKeyCodeToIndex(nKeyCode);
        if (_stricmp("", g_aszLocalizedKeyNames[g_nCurrentLanguageIndex][nMappedIndex]) != 0) {
            return g_aszLocalizedKeyNames[g_nCurrentLanguageIndex][nMappedIndex];
        }
        return m_aDefaultKeyNames[MapKeyCodeToIndex(m_aBoundKeyCodes[nSlotIndex])].m_szName;
    }

    return m_aDefaultKeyNames[MapKeyCodeToIndex(nKeyCode)].m_szName;
}
