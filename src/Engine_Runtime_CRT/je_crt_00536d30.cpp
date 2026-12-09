// Function: je_crt_00536d30
// Address:  0x00536d30 (220 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:40:34.472Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00536d30
/*
 * Notes:
 * CGuiListScreen::RebuildList refreshes the items in an embedded CGuiListWidget (at this+0xd4) while preserving scroll position and updating the action button's enabled visual alpha (ret 0x4, taking bAdvanceNext).
 * 
 * First, it snapshots the list's 12-byte SListScrollState (short m_wSelectedIndex at +0x0, int m_nScrollOffset at +0x4, int m_nStateFlag at +0x8) into a local stack frame via SaveScrollState(&state), then calls ClearEntries() and PopulateEntries() on this.
 * 
 * If state.m_wSelectedIndex >= 0, it restores the saved scroll state by passing state by value (12 bytes copied onto the stack) to m_List.RestoreScrollState(state). When bAdvanceNext is non-zero, state.m_nStateFlag is 0, and state.m_wSelectedIndex + 1 < m_List.m_nItemCount (this+0x5c4), it selects item state.m_wSelectedIndex + 1 via SelectItem(idx, 0). Conversely, if state.m_wSelectedIndex < 0 and m_List.m_nItemCount > 0, it selects item 0 via SelectItem(0, 0).
 * 
 * Finally, it checks whether the active player creature (g_pGameApp->m_pWorld->GetActivePlayer()) is action-locked via IsActionLocked() or whether the list is empty; if so it selects alpha 0.5f, otherwise 1.0f, and applies it to m_ActionButton (this+0x2300) via SetColorAlpha(0, fAlpha, 1.0f, 0, 0, 1). Under MSVC 7.1 (/O2), writing fAlpha in an explicit if/else reuses the dead bAdvanceNext parameter slot at [esp+0x18] in exact instruction order across all 66 instructions.
 */

struct SListScrollState {
    short m_wSelectedIndex;
    int m_nScrollOffset;
    int m_nStateFlag;
};

class CGuiListWidget {
public:
    unsigned char m_pad00[0x4f0];
    int m_nItemCount;

    void SaveScrollState(SListScrollState* pState);
    void RestoreScrollState(SListScrollState state);
    void SelectItem(int nIndex, int bNotify);
};

class CGuiButtonWidget {
public:
    void SetColorAlpha(int nMode, float fAlpha, float fDuration, int nArg4, int nArg5, int nArg6);
};

class CPlayerCreature {
public:
    int IsActionLocked();
};

class CGameWorld {
public:
    CPlayerCreature* GetActivePlayer();
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pWorld;
};

extern CGameApp* g_pGameApp;

class CGuiListScreen {
public:
    unsigned char m_pad00[0xd4];
    CGuiListWidget m_List;
    unsigned char m_pad5C8[0x1d38];
    CGuiButtonWidget m_ActionButton;

    void ClearEntries();
    void PopulateEntries();
    void RebuildList(int bAdvanceNext);
};

void CGuiListScreen::RebuildList(int bAdvanceNext) {
    SListScrollState state;
    m_List.SaveScrollState(&state);
    ClearEntries();
    PopulateEntries();

    if (state.m_wSelectedIndex >= 0) {
        m_List.RestoreScrollState(state);
        if (bAdvanceNext && state.m_nStateFlag == 0 && state.m_wSelectedIndex + 1 < m_List.m_nItemCount) {
            m_List.SelectItem(state.m_wSelectedIndex + 1, 0);
        }
    } else if (m_List.m_nItemCount > 0) {
        m_List.SelectItem(0, 0);
    }

    float fAlpha;
    if (g_pGameApp->m_pWorld->GetActivePlayer()->IsActionLocked() || m_List.m_nItemCount == 0) {
        fAlpha = 0.5f;
    } else {
        fAlpha = 1.0f;
    }
    m_ActionButton.SetColorAlpha(0, fAlpha, 1.0f, 0, 0, 1);
}
