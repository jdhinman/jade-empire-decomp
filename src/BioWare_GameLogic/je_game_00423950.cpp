// Function: je_game_00423950
// Address:  0x00423950 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:56.461Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423950
/*
 * Notes:
 * Subsystem & Role:
 * Localized string emptiness predicate CLocalizedString::IsEmpty in BioWare_GameLogic.cpp. Determines whether a localized string entry has neither a valid TLK string reference (m_nStrRef == -1 at +0x0C) nor any non-empty override text (m_szText == NULL or m_szText[0] == '\0' at +0x00).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): const CLocalizedString* containing:
 *   - +0x00: const char* m_szText (optional raw text override).
 *   - +0x0C: int m_nStrRef (TLK string table reference; -1 = none).
 * 
 * Algorithm & Side Effects:
 * 1. Checks m_nStrRef == -1 (0xFFFFFFFF); if valid (>= 0 or != -1), returns 0.
 * 2. Loads m_szText into EAX; if NULL or *m_szText == 0, returns 1; otherwise returns 0.
 * 
 * Compiler Codegen Notes:
 * Explicit if (...) return 1; return 0; yields the exact 11-instruction branch layout with mov eax, 1; ret and xor eax, eax; ret.
 */

class CLocalizedString {
public:
    const char* m_szText;
    unsigned char m_pad04[0x8];
    int m_nStrRef;

    int IsEmpty() const;
};

int CLocalizedString::IsEmpty() const {
    if (m_nStrRef == -1 && (m_szText == 0 || m_szText[0] == 0)) {
        return 1;
    }
    return 0;
}
