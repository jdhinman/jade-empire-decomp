// Function: je_crt_0057cc40
// Address:  0x0057cc40 (824 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:46:46.996Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057cc40
/*
 * Notes:
 * CPanelJournalList::PopulateList refreshes the four-column UI list panel on the style/character screen, updates header and skill-point status labels, and preserves row selection.
 * 
 * Parameters & Key Offsets:
 * - `this` (CPanelJournalList*): caption visibility bitfield at +0xA7C (bit 6), title label `m_labelTitle` at +0xC3C, four `CGuiListColumn` controls `m_aColumns[4]` at +0xC74 (stride 0x554; `int16_t m_nSelectedRow` at +0x51E), `m_labelPointsValue` at +0x2ACC, `m_labelPrompt` at +0x2F84, and `CExoArrayList<SListItem*> m_aItems` at +0x390C.
 * - Reads `g_pAppManager->m_nFilterMode` (+0xEC20) and `CGameCreature::m_nSkillPoints` (+0x83C) via `GetPlayerCreature()`.
 * 
 * Algorithm & Side Effects:
 * 1. Captures the selected item ID from `m_aColumns[1].m_nSelectedRow` if >= 0 (bounds-checked `operator[]` asserts at `../commoninclude\exobase.h` line 0x72B).
 * 2. Clears all 4 columns, lazily calls `LoadItems()` if empty, and sorts via a 4-case jump table (`SortByCategory0..3`).
 * 3. Sets `m_labelTitle` StrRef to 0xD169 for filter -1, else row `nFilterMode` col 3 in 2DA 0x2B (0 on failure).
 * 4. If a player exists, formats `m_nSkillPoints` (`"%d"`), toggles value/caption visibility on `nPoints > 0`, and sets prompt StrRef 0x12EC8 (visible) vs 0xCCC6 (hidden).
 * 5. When `m_aItems` is non-empty, populates `CExoArrayList<void*> aColEntries[4]`, tracks matching `nSelectedItemId`, binds all 4 columns via `SetEntries(..., 1, 0, 0, 1)`, clears bit 4 (`SetHighlight(0)`) on column-0 row controls, and restores selection.
 * 
 * Codegen: MSVC 7.1 `/O2 /EHsc` with 2 EH states (`sPoints` and `aColEntries[4]`), hoisted `0xFFFFFFEF` bitmask in `ebp`, and tail-duplicated epilogue for the empty-list path.
 */

typedef unsigned int uint32_t;
typedef short int16_t;

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    ~CExoString();
};

extern void FormatExoString(CExoString& sOut, const char* szFormat, ...);

template <typename T>
class CExoArrayList {
public:
    int m_nLength;
    int m_nAllocated;
    T* m_pData;

    CExoArrayList();
    ~CExoArrayList();

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

class C2DA {
public:
    int GetINTEntry(int nRow, int nCol, int* pValue);
};

class C2DAManager {
public:
    C2DA* Get2DA(int nTableId);
};

class CGameCreature {
public:
    int m_nPad0[527];
    int m_nSkillPoints;
};

class CClientExoApp {
public:
    CGameCreature* GetPlayerCreature();
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;
    int m_nPad1[15071];
    int m_nFilterMode;
};

extern C2DAManager** g_pp2DAManager;
extern CAppManager* g_pAppManager;

struct SListItem {
    int m_nId;
};

class CGuiRowControl {
public:
    int m_nPad0[14];
    uint32_t m_nFlags0 : 4;
    uint32_t m_bHighlight : 1;
    uint32_t m_nFlagsRest : 27;
    void SetHighlight(int bVal) { m_bHighlight = bVal; }
};

class CGuiTextLabel {
public:
    int m_nPad0[12];
    uint32_t m_nFlags0 : 6;
    uint32_t m_bVisible : 1;
    uint32_t m_nFlagsRest : 25;

    void SetText(const CExoString* pText);
    void SetStrRef(int nStrRef);
    void SetVisible(int bVis) { m_bVisible = bVis; }
};

class CGuiListColumn {
public:
    int m_nPad0[327];
    int16_t m_nPadHalf;
    int16_t m_nSelectedRow;
    int m_nPad1[11];

    void Clear();
    void SetEntries(CExoArrayList<void*>* pEntries, int bParam2, int nParam3, int nParam4, int bParam5);
    CGuiRowControl* GetRowControl(int nRow);
    void SetSelectedRow(int nRow, int bParam2);
};

class CPanelJournalList {
public:
    int m_nPad0[671];
    uint32_t m_nCaptionFlags0 : 6;
    uint32_t m_bCaptionVisible : 1;
    uint32_t m_nCaptionFlagsRest : 25;
    int m_nPad1[111];
    CGuiTextLabel m_labelTitle;
    int m_nPad2[1];
    CGuiListColumn m_aColumns[4];
    int m_nPad3[573];
    CGuiTextLabel m_labelPointsValue;
    int m_nPad4[288];
    CGuiTextLabel m_labelPrompt;
    int m_nPad5[611];
    CExoArrayList<SListItem*> m_aItems;

    void LoadItems();
    void SortByCategory0();
    void SortByCategory1();
    void SortByCategory2();
    void SortByCategory3();
    void BuildRowEntries(int nIndex, CExoArrayList<void*>* pColEntries);
    int PopulateList();
};

int CPanelJournalList::PopulateList() {
    int nSelectedItemId;
    int nCurRow = m_aColumns[1].m_nSelectedRow;
    if (nCurRow >= 0) {
        nSelectedItemId = m_aItems[nCurRow]->m_nId;
    } else {
        nSelectedItemId = -1;
    }

    int nFilterMode = g_pAppManager->m_nFilterMode;
    CGameCreature* pPlayer = g_pAppManager->m_pClientExoApp->GetPlayerCreature();

    for (int i = 0; i < 4; ++i) {
        m_aColumns[i].Clear();
    }

    if (m_aItems.m_nLength == 0) {
        LoadItems();
    }

    switch (nFilterMode) {
    case 0:
        SortByCategory0();
        break;
    case 1:
        SortByCategory1();
        break;
    case 2:
        SortByCategory2();
        break;
    case 3:
        SortByCategory3();
        break;
    default:
        break;
    }

    int nTitleStrRef;
    if (nFilterMode == -1) {
        nTitleStrRef = 0xd169;
    } else {
        int nTmpStrRef;
        C2DA* p2DA = (*g_pp2DAManager)->Get2DA(0x2b);
        nTitleStrRef = p2DA->GetINTEntry(nFilterMode, 3, &nTmpStrRef) ? nTmpStrRef : 0;
    }
    m_labelTitle.SetStrRef(nTitleStrRef);

    if (pPlayer != 0) {
        CExoString sPoints;
        int nPoints = pPlayer->m_nSkillPoints;
        FormatExoString(sPoints, "%d", nPoints);
        m_labelPointsValue.SetText(&sPoints);

        int bHasPoints = (nPoints > 0);
        m_labelPointsValue.SetVisible(bHasPoints);
        m_bCaptionVisible = bHasPoints;

        if (nPoints != 0) {
            m_labelPrompt.SetStrRef(0x12ec8);
            m_labelPrompt.SetVisible(1);
        } else {
            m_labelPrompt.SetStrRef(0xccc6);
            m_labelPrompt.SetVisible(0);
        }
    }

    int nItemCount = m_aItems.m_nLength;
    if (nItemCount != 0) {
        CExoArrayList<void*> aColEntries[4];
        int nNewSelectedRow = 0;
        for (int i = 0; i < nItemCount; ++i) {
            BuildRowEntries(i, aColEntries);
            if (m_aItems[i]->m_nId == nSelectedItemId) {
                nNewSelectedRow = i;
            }
        }

        for (int col = 0; col < 4; ++col) {
            m_aColumns[col].SetEntries(&aColEntries[col], 1, 0, 0, 1);
            if (col == 0) {
                for (int row = 0; row < aColEntries[0].m_nLength; ++row) {
                    m_aColumns[0].GetRowControl(row)->SetHighlight(0);
                }
            }
        }

        m_aColumns[0].SetSelectedRow(nNewSelectedRow, 0);
    }
    return nItemCount;
}
