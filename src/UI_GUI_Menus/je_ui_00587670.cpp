// Function: je_ui_00587670
// Address:  0x00587670 (313 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:01:11.390Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00587670
/*
 * Notes:
 * Updates the description text label (`m_lblDescription` at `+0xA50`) of a Jade Empire UI menu panel (`CSWGuiMenuPanel::UpdateSelectedDescription`) from 2DA lookup tables.
 * 
 * Parameters & Key Fields:
 * `__thiscall` member function taking two unused 32-bit arguments (`ret 0x8`). Uses `m_pMenuTable` (`+0xD4`, `C2DA*`), `m_lblDescription` (`+0xA50`), `m_nEntryType` (`+0x3060`), `m_nSpecialKey` (`+0x30D8`), `m_nSubCount` (`+0x30F0`), `m_nColumnIndex` (`+0x3128`), and `m_nCategoryIndex` (`+0x312C`). Fetches 2DA table `0x57` from `g_pRulesManager->m_p2DAManager` (`ds:0x76C928`).
 * 
 * Algorithm & Side Effects:
 * 1. Reads `nRowIndex` via `m_pMenuTable->GetINTEntry(m_nCategoryIndex, m_nColumnIndex + 2, &nRowIndex)` (`0x658500`).
 * 2. Reads `nStrRef` from column `1` of 2DA `0x57` at row `nRowIndex`.
 * 3. For categories other than `4` and `3`: if `nStrRef == 0x1CEFC` (118524) and `m_nSubCount > 0`, checks three specific `(m_nEntryType, m_nSpecialKey)` pairs (`(0x1D, 0x950E)`, `(0x27, 0x1E6AB)`, `(0x31, 0x96ED)`) and overrides `nStrRef` to `0x1FCCA` (130250), then calls `m_lblDescription.SetStrRef(nStrRef)` (`0x5292F0`).
 * 4. For categories `4` or `3`: constructs an empty 12-byte `CExoString` (`""`), passes it to `m_lblDescription.SetText(sEmpty)` (`0x529280`), and unwinds it under SEH state 0.
 * 
 * Codegen Details:
 * Using `if (m_nCategoryIndex != 4 && m_nCategoryIndex != 3) { ... } else { CExoString12 sEmpty; sEmpty = ""; ... }` keeps the `SetStrRef` fast path inline and places the SEH-guarded empty-string `SetText` branch at the tail of the function, matching all 83 instructions exactly.
 */

#include "je_common.h"

class CExoString12 {
public:
    char* m_sString;
    int m_nLength;
    int m_nBufferLength;

    CExoString12();
    ~CExoString12();
    CExoString12& operator=(const char* pszText);
};

class C2DA {
public:
    int GetINTEntry(int nRow, int nCol, int* pValue);
};

class C2DAManager {
public:
    C2DA* Get2DA(int nTableId);
};

struct CRulesManager {
    C2DAManager* m_p2DAManager;
};

extern CRulesManager* g_pRulesManager;

class CGuiTextLabel {
public:
    void SetText(const CExoString12& sText);
    void SetStrRef(int nStrRef);
};

class CSWGuiMenuPanel {
public:
    unsigned char m_pad00[0xD4];
    C2DA* m_pMenuTable;
    unsigned char m_padD8[0x978];
    CGuiTextLabel m_lblDescription;
    unsigned char m_padA51[0x260F];
    int m_nEntryType;
    unsigned char m_pad3064[0x74];
    int m_nSpecialKey;
    unsigned char m_pad30DC[0x14];
    int m_nSubCount;
    unsigned char m_pad30F4[0x34];
    int m_nColumnIndex;
    int m_nCategoryIndex;

    void UpdateSelectedDescription(int nParam1, int nParam2);
};

void CSWGuiMenuPanel::UpdateSelectedDescription(int nParam1, int nParam2) {
    C2DA* pStringTable = g_pRulesManager->m_p2DAManager->Get2DA(0x57);
    int nRowIndex;
    int nStrRef;

    m_pMenuTable->GetINTEntry(m_nCategoryIndex, m_nColumnIndex + 2, &nRowIndex);
    pStringTable->GetINTEntry(nRowIndex, 1, &nStrRef);

    if (m_nCategoryIndex != 4 && m_nCategoryIndex != 3) {
        if (nStrRef == 0x1CEFC && m_nSubCount > 0 &&
            ((m_nEntryType == 0x1D && m_nSpecialKey == 0x950E) ||
             (m_nEntryType == 0x27 && m_nSpecialKey == 0x1E6AB) ||
             (m_nEntryType == 0x31 && m_nSpecialKey == 0x96ED))) {
            nStrRef = 0x1FCCA;
        }
        m_lblDescription.SetStrRef(nStrRef);
    } else {
        CExoString12 sEmpty;
        sEmpty = "";
        m_lblDescription.SetText(sEmpty);
    }
}
