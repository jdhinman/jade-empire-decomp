// Function: je_ui_00545180
// Address:  0x00545180 (533 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:05:07.821Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00545180
/*
 * Notes:
 * CGuiMenu::sub_00545180 handles directional list navigation (direction -1 or +1) between two synchronized GUI lists (m_listA at +0xd4 and m_listB at +0x620) in a Jade Empire menu screen. When menu state (m_nState at +0x6038) is 3 or 7, it clears bit 0x400 in m_nFlags (+0x48) and exits early. Otherwise, if the focus control (m_pFocusCtrl at +0x2c) is active and direction is +1, it either moves focus to control +0x1aec when m_listA selection is 0, or forwards event 0x19 to m_listB and syncs m_listA scroll/selection when state is 1. When no focus control is active and direction is +1, it selects the last item (GetCount() - 1) of both m_listB and m_listA and focuses each in turn. Finally, it updates the description text control (m_text2d3c) using TLK string 0x1fe88 when m_listB selection is 0xf, or 0x1fe59 otherwise.
 */

#include "je_common.h"

struct CTextString {
    char* m_s;
    uint32_t m_len;
    uint32_t m_cap;
    CTextString();
    CTextString(const char* text);
    ~CTextString();
    const char* CStr();
};

struct CTextString16 : CTextString {
    uint32_t m_extra;
    CTextString16();
    ~CTextString16();
};

struct CTlkTable {
    uint8_t m_pad00[0xc];
    uint8_t m_bReset;
    void FetchString(uint32_t strRef, CTextString* outStr, int gender, int flag);
    inline void FetchWithReset(uint32_t strRef, CTextString* outStr, int gender, int flag) {
        m_bReset = 0;
        FetchString(strRef, outStr, gender, flag);
    }
};

struct CExoApp {
    uint8_t m_pad00[0x10];
    CTlkTable* m_pTlkTable;
    inline CTlkTable* GetTlkTable() { return m_pTlkTable; }
    inline void FetchString(uint32_t strRef, CTextString* outStr, int gender, int flag) {
        CTlkTable* tlk = m_pTlkTable;
        tlk->m_bReset = 0;
        tlk->FetchString(strRef, outStr, gender, flag);
    }
};

struct CAppHolder {
    CExoApp* m_pApp;
};

extern CExoApp* g_pExoApp;
extern CAppHolder g_appHolder;

static inline CTlkTable* GetGlobalTlkTable() {
    return g_pExoApp->m_pTlkTable;
}

struct CFocusControl {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual int IsActive();
};

struct CGuiList {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void SendEvent(int eventId, int param);

    uint8_t m_pad04[0x4ec];
    int32_t m_nCount;
    int32_t GetCount() const { return m_nCount; }
    uint8_t m_pad4f4[0x2a];
    int16_t m_nSelected;
    int16_t m_nScrollPos;
    uint8_t m_pad522[0x2a];

    void SetSelection(int index, int notify);
    inline void SelectOffset(int offset) {
        SetSelection(m_nCount + offset, 1);
    }
    inline void SelectLast() {
        SetSelection(m_nCount - 1, 1);
    }
    inline void CopyScrollAndSelect(int16_t scroll, int16_t sel) {
        m_nScrollPos = scroll;
        SetSelection(sel, 0);
    }
    inline CGuiList* SetScrollPosChain(int16_t scroll) {
        m_nScrollPos = scroll;
        return this;
    }
};

struct CGuiText {
    uint32_t m_data;
    void SetTextByStrRef(uint32_t strRef);
    void SetText(const CTextString* text);
};

struct CGuiMenu {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void SetFocus(void* ctrl, int flag);

    uint8_t m_pad04[0x28];
    CFocusControl* m_pFocusCtrl;
    uint8_t m_pad30[0x18];
    uint32_t m_nFlags;
    uint8_t m_pad4c[0x88];
    CGuiList m_listA;
    CGuiList m_listB;
    uint8_t m_padB6c[0xf80];
    uint32_t m_ctrl1aec;
    uint8_t m_pad1af0[0x124c];
    CGuiText m_text2d3c;
    uint8_t m_pad2d40[0x32f8];
    int32_t m_nState;

    void sub_00545180(int unusedArg, int direction);
};

void CGuiMenu::sub_00545180(int unusedArg, int direction) {
    (void)unusedArg;
    int32_t state = m_nState;
    if (state == 7 || state == 3) {
        m_nFlags &= ~0x400u;
        return;
    }

    if (direction == -1 || direction == 1) {
        if (m_pFocusCtrl != 0 && m_pFocusCtrl->IsActive() != 0) {
            m_nFlags &= ~0x400u;
            if (m_listA.m_nSelected == 0) {
                if (direction == 1) {
                    m_listA.SetSelection(-1, 0);
                    m_listB.SetSelection(-1, 0);
                    SetFocus(&m_ctrl1aec, 0);
                }
            } else if (direction == 1 && m_nState == 1) {
                m_nFlags &= ~0x400u;
                m_listB.SendEvent(0x19, 1);
                m_listA.SetScrollPosChain(m_listB.m_nScrollPos)->SetSelection(m_listB.m_nSelected, 0);
            }
        } else if (direction == 1) {
            m_listB.SetSelection(m_listB.GetCount() - 1, 1);
            SetFocus(&m_listB, 0);
            m_listA.SetSelection(m_listA.GetCount() - 1, 1);
            SetFocus(&m_listA, 0);
        }
    }

    if (m_listB.m_nSelected == 0xf) {
        m_text2d3c.SetTextByStrRef(0x1fe88u);
    } else {
        CTextString16 fetched;
        g_appHolder.m_pApp->m_pTlkTable->FetchWithReset(0x1fe59u, &fetched, 0, 1);
        CTextString copy(fetched.CStr());
        m_text2d3c.SetText(&copy);
    }
}
