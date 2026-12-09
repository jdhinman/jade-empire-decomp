// Function: je_crt_00553210
// Address:  0x00553210 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:27:09.926Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00553210
/*
 * Notes:
 * Function: CGUICharacterSheetPanel::OnListSelectionChanged(CGUIListBox* pList, int nEventType)
 * Subsystem: UI / Character Sheet & Stat List Panel
 * 
 * Role: Handles selection changes across the character sheet panel's embedded list boxes, refreshing the detail view with either the player creature's level byte or the list's selected value, and activating the corresponding help/description UI control via m_pControlMap.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CGUICharacterSheetPanel:
 *   - +0x28: CGUIControlMap* m_pControlMap (virtual GetControlById(int) at vtable +0x00; control->Activate() at 0x00560520).
 *   - +0x297c: CGUIListBox m_listPrimary (size 0x2c4; int m_nSelectedValue at +0x4c).
 *   - +0x2c40: CGUIListBox m_listSecondary (size 0x2c4).
 *   - +0x2f04: CGUIListBox m_listTertiary (size 0x2c4).
 * - pList (CGUIListBox*): Newly focused/selected list box; returns immediately if NULL.
 * - Global g_pGameApp (0x0076c924) -> +0xa0 (CClientExoApp*, GetPlayerCreature at 0x00424700).
 * - CGameCreature +0x1144: unsigned char m_nLevel.
 * 
 * Algorithm & Side Effects:
 * 1. Guards against NULL pList and NULL pPlayer = GetPlayerCreature().
 * 2. Computes nVal = pPlayer->m_nLevel when pList is &m_listPrimary or &m_listSecondary, otherwise pList->m_nSelectedValue, and calls RefreshDetails(nVal) (0x00552db0).
 * 3. Activates control 0x1fce1 (primary), 0x1fce2 (secondary), 0x15a2a (tertiary), or 0x1fce3 (default fallback).
 * 
 * Compiler Notes:
 * Unifying the RefreshDetails(nVal) call merges both branches into a single push eax, and MSVC 7.1 tail-duplicates the control activation and epilogue across all four if/else-if/else branches while hoisting m_pControlMap into ecx.
 */

struct CGUIControl {
    void Activate();
};

struct CGUIControlMap {
    virtual CGUIControl* GetControlById(int nControlId);
};

struct CGUIListBox {
    unsigned char m_pad00[0x4c];
    int m_nSelectedValue;
    unsigned char m_pad50[0x274];
};

struct CGameCreature {
    unsigned char m_pad0000[0x1144];
    unsigned char m_nLevel;
};

struct CClientExoApp {
    CGameCreature* GetPlayerCreature();
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CClientExoApp* m_pClientApp;
};

extern CGameApp* g_pGameApp;

class CGUICharacterSheetPanel {
public:
    unsigned char m_pad0000[0x28];
    CGUIControlMap* m_pControlMap;
    unsigned char m_pad002C[0x2950];
    CGUIListBox m_listPrimary;
    CGUIListBox m_listSecondary;
    CGUIListBox m_listTertiary;

    void RefreshDetails(int nValue);
    void OnListSelectionChanged(CGUIListBox* pList, int nEventType);
};

void CGUICharacterSheetPanel::OnListSelectionChanged(CGUIListBox* pList, int nEventType) {
    if (!pList) {
        return;
    }

    CGameCreature* pPlayer = g_pGameApp->m_pClientApp->GetPlayerCreature();
    if (!pPlayer) {
        return;
    }

    int nVal;
    if (pList == &m_listPrimary || pList == &m_listSecondary) {
        nVal = pPlayer->m_nLevel;
    } else {
        nVal = pList->m_nSelectedValue;
    }
    RefreshDetails(nVal);

    if (pList == &m_listPrimary) {
        m_pControlMap->GetControlById(0x1fce1)->Activate();
    } else if (pList == &m_listSecondary) {
        m_pControlMap->GetControlById(0x1fce2)->Activate();
    } else if (pList == &m_listTertiary) {
        m_pControlMap->GetControlById(0x15a2a)->Activate();
    } else {
        m_pControlMap->GetControlById(0x1fce3)->Activate();
    }
}
