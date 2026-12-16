// Function: je_ui_00587050
// Address:  0x00587050 (1234 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:47:52.281Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00587050
/*
 * Notes:
 * CGuiStyleUpgradeMenu::UpdateTierRow refreshes a single 5-tier upgrade row in the combat style / skill upgrade GUI screen (`UI_GUI_Menus.cpp`).
 * 
 * Parameters (`__thiscall`, 7 stack arguments, returns 0):
 * - `nRowIndex` (`unsigned char`): 1-based row index (row `nRowIndex - 1` is queried in the 2DA table at `this+0xD4`).
 * - `pHeader`: row label control whose `CGuiText` sub-object at `+0x1B8` receives the localized StrRef read from column 1 of `m_pStyle2DA` (column 0 is also read into an unused local).
 * - `pSlot1..pSlot5`: the five tier icon controls for the row, each holding a `CGuiTexture` sub-object at `+0x100`.
 * 
 * Algorithm & side effects:
 * 1. Evaluates tiers 5 down to 1 via `m_skillTree.IsTierUnlocked(nRowIndex, tier)` (`this+0x3070`).
 * 2. Sets each unlocked tier's texture to `"select"` and each locked tier's texture to `"unselect"`. Whenever tier `k` (for `k = 4, 3, 2, 1`) is locked, it additionally dims the next higher tier slot `k + 1` to `"unselectd"` to visually indicate a prerequisite lock.
 * 3. If `nRowIndex - 1 == m_nSelectedRow` (`this+0x312C`) and focus (`this+0x2C`) is not on the back button (`this+0x1794`), switches on `m_nSelectedCol` (`this+0x3128`, cases 0..4) to override the focused slot with `"selecth"` or `"unselecth"`.
 * 
 * Compiler codegen notes:
 * Passing string literals to an inline `CGuiTierSlot::SetTexture(const CResRef&)` wrapper triggers implicit `CResRef(const char*)` temporary construction before `push 0` and yields the exact `0xB8`-byte stack frame (one shared `CResRef` slot across the 5 tier `if`/`else` blocks and 9 non-overlapping `CResRef` slots across the 5-case jump table) with zero `/GS` cookie overhead.
 */

struct CResRef {
    int m_nData[4];
    CResRef(const char* szName);
};

struct C2DA {
    int GetINTEntry(int nRow, int nColumn, int* pOutValue);
};

struct CGuiText {
    void SetStrRef(int nStrRef);
};

struct CGuiHeaderControl {
    unsigned char m_pad00[0x1B8];
    CGuiText m_text;
};

struct CGuiTexture {
    void SetTexture(const CResRef& resRef, int nFlags);
};

struct CGuiTierSlot {
    unsigned char m_pad00[0x100];
    CGuiTexture m_texture;
    void SetTexture(const CResRef& resRef) {
        m_texture.SetTexture(resRef, 0);
    }
};

struct CGuiSkillTree {
    int m_nDummy;
    int IsTierUnlocked(int nRow, int nTier);
};

class CGuiStyleUpgradeMenu {
public:
    unsigned char m_pad00[0x2C];
    void* m_pFocusedControl;       // 0x2C
    unsigned char m_pad30[0xA4];
    C2DA* m_pStyle2DA;             // 0xD4
    unsigned char m_padD8[0x16BC];
    int m_backButton;              // 0x1794
    unsigned char m_pad1798[0x18D8];
    CGuiSkillTree m_skillTree;     // 0x3070
    unsigned char m_pad3074[0xB4];
    int m_nSelectedCol;            // 0x3128
    int m_nSelectedRow;            // 0x312C

    int UpdateTierRow(
        unsigned char nRowIndex,
        CGuiHeaderControl* pHeader,
        CGuiTierSlot* pSlot1,
        CGuiTierSlot* pSlot2,
        CGuiTierSlot* pSlot3,
        CGuiTierSlot* pSlot4,
        CGuiTierSlot* pSlot5);
};

int CGuiStyleUpgradeMenu::UpdateTierRow(
    unsigned char nRowIndex,
    CGuiHeaderControl* pHeader,
    CGuiTierSlot* pSlot1,
    CGuiTierSlot* pSlot2,
    CGuiTierSlot* pSlot3,
    CGuiTierSlot* pSlot4,
    CGuiTierSlot* pSlot5)
{
    int nUnusedVal;
    int nStrRef;
    m_pStyle2DA->GetINTEntry(nRowIndex - 1, 0, &nUnusedVal);
    m_pStyle2DA->GetINTEntry(nRowIndex - 1, 1, &nStrRef);
    pHeader->m_text.SetStrRef(nStrRef);

    if (m_skillTree.IsTierUnlocked(nRowIndex, 5)) {
        pSlot5->SetTexture("select");
    } else {
        pSlot5->SetTexture("unselect");
    }

    if (m_skillTree.IsTierUnlocked(nRowIndex, 4)) {
        pSlot4->SetTexture("select");
    } else {
        pSlot4->SetTexture("unselect");
        pSlot5->SetTexture("unselectd");
    }

    if (m_skillTree.IsTierUnlocked(nRowIndex, 3)) {
        pSlot3->SetTexture("select");
    } else {
        pSlot3->SetTexture("unselect");
        pSlot4->SetTexture("unselectd");
    }

    if (m_skillTree.IsTierUnlocked(nRowIndex, 2)) {
        pSlot2->SetTexture("select");
    } else {
        pSlot2->SetTexture("unselect");
        pSlot3->SetTexture("unselectd");
    }

    if (m_skillTree.IsTierUnlocked(nRowIndex, 1)) {
        pSlot1->SetTexture("select");
    } else {
        pSlot1->SetTexture("unselect");
        pSlot2->SetTexture("unselectd");
    }

    if (nRowIndex - 1 == m_nSelectedRow && m_pFocusedControl != &m_backButton) {
        switch (m_nSelectedCol) {
        case 0:
            if (m_skillTree.IsTierUnlocked(nRowIndex, 1)) {
                pSlot1->SetTexture("selecth");
            } else {
                pSlot1->SetTexture("unselecth");
            }
            break;
        case 1:
            if (m_skillTree.IsTierUnlocked(nRowIndex, 2)) {
                pSlot2->SetTexture("selecth");
            } else {
                pSlot2->SetTexture("unselecth");
            }
            break;
        case 2:
            if (m_skillTree.IsTierUnlocked(nRowIndex, 3)) {
                pSlot3->SetTexture("selecth");
            } else {
                pSlot3->SetTexture("unselecth");
            }
            break;
        case 3:
            if (m_skillTree.IsTierUnlocked(nRowIndex, 4)) {
                pSlot4->SetTexture("selecth");
            } else {
                pSlot4->SetTexture("unselecth");
            }
            break;
        case 4:
            if (m_skillTree.IsTierUnlocked(nRowIndex, 5)) {
                pSlot5->SetTexture("selecth");
            } else {
                pSlot5->SetTexture("unselecth");
            }
            break;
        }
    }

    return 0;
}
