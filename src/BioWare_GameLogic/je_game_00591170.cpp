// Function: je_game_00591170
// Address:  0x00591170 (441 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:45:44.157Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00591170
/*
 * Notes:
 * CUICarousel::Rotate(int nDir) (0x00591170, 441 bytes) is a __thiscall UI controller method (called from 0x006825C0) that rotates a 3-slot Jade Empire UI carousel/wheel by nDir (+1 or -1), skipping unoccupied slots and animating each slot's screen bounds, alpha opacity, and active description panel height.
 * 
 * Class Layout:
 * - +0x00d4: CUICarouselSlot m_aSlots[3] (stride 0x1f0; each slot has a vtable ptr, SUIRect m_rcCurrent at +0x4, and CUIAnimator m_anim at +0x54 with float m_fAlpha at +0xa8).
 * - +0x06a4: CUIPanel m_panel (virtual SetRect at vtable+0x4, SUIRect m_rc at +0x4).
 * - +0x0794: CUIPaddingCtrl m_padCtrl (GetPadding at 0x00526C10).
 * - +0x0800: CUITextHeightCtrl m_heightCtrl (GetHeight at 0x005277E0).
 * - +0x085c: CUITextBox m_textBox (SetStrRef at 0x005292F0).
 * - +0x1434: SUIRect m_aTargetRects[3] (16-byte target rects for positions 0..2).
 * - +0x1464: int m_anSlotPos[3], +0x1470: int m_anSlotIds[3], +0x147c: int m_nSelected, +0x1480: int m_nCount.
 * 
 * Algorithm & Compiler Codegen:
 * Returns immediately if m_nCount <= 1 or m_nSelected == -1. Updates m_nSelected = m_nSelected - nDir wrapped into [0, 2]; if m_anSlotIds[m_nSelected] == -1, restores m_nSelected and tail-recurses with Rotate(-nDir) (compiled by MSVC 7.1 into a loop with negated nDir). Then iterates over all 3 slots, advancing m_anSlotPos[i] modulo 3, animating bounds over 0.2s (0x0052A300), and animating alpha (0x0052A640) to 1.0f (+0.1f) for the front slot (pos 0) or 0.4f (-0.1f) for background slots. For the front slot, looks up the entry's StrRef in g_pRules->m_pEntries[id] (0x84-byte stride, field +0x78), updates m_textBox, and resizes m_panel using height + 2 * padding.
 */

struct SUIRect {
    int x;
    int y;
    int w;
    int h;
};

struct CUIAnimator {
    unsigned char m_pad00[0xa8];
    float m_fAlpha;
    unsigned char m_padAC[0xf0]; // total 0x19c

    void AnimateRect(SUIRect* pFrom, SUIRect* pTo, float fDuration, int a, int b);
    void AnimateAlpha(float fFrom, float fTo, float fStep, float fDuration, int a, int b);
};

struct CUICarouselSlot {
    void* m_pVtable;
    SUIRect m_rcCurrent;           // +0x04
    unsigned char m_pad14[0x40];
    CUIAnimator m_anim;            // +0x54, total size 0x1f0
};

struct CUIPanel {
    virtual void Pad00();
    virtual void SetRect(SUIRect* pRect);
    SUIRect m_rc;                  // +0x04
    unsigned char m_pad14[0xdc];   // total 0xf0 -> 0x6a4 + 0xf0 = 0x794
};

struct CUIPaddingCtrl {
    unsigned char m_pad00[0x6c];   // 0x794 + 0x6c = 0x800
    int GetPadding();
};

struct CUITextHeightCtrl {
    unsigned char m_pad00[0x5c];   // 0x800 + 0x5c = 0x85c
    int GetHeight(int nFlag);
};

struct CUITextBox {
    void SetStrRef(int nStrRef);
};

struct SRuleEntry {
    unsigned char m_pad00[0x78];
    int m_nStrRef;
    unsigned char m_pad7c[0x8];    // total 0x84 = 33 * 4
};

struct CGameRules {
    unsigned char m_pad00[0x20dbc];
    SRuleEntry* m_pEntries;
};

extern CGameRules* g_pRules;

class CUICarousel {
public:
    unsigned char m_pad00[0xd4];
    CUICarouselSlot m_aSlots[3];   // +0xd4 .. +0x6a3 (3 * 0x1f0 = 0x5d0)
    CUIPanel m_panel;              // +0x6a4
    CUIPaddingCtrl m_padCtrl;      // +0x794
    CUITextHeightCtrl m_heightCtrl;// +0x800
    CUITextBox m_textBox;          // +0x85c
    unsigned char m_pad85d[0xbd7]; // 0x85d + 0xbd7 = 0x1434
    SUIRect m_aTargetRects[3];     // +0x1434 .. +0x1463
    int m_anSlotPos[3];            // +0x1464 .. +0x146f
    int m_anSlotIds[3];            // +0x1470 .. +0x147b
    int m_nSelected;               // +0x147c
    int m_nCount;                  // +0x1480

    void Rotate(int nDir);
};

void CUICarousel::Rotate(int nDir) {
    if (m_nCount <= 1) {
        return;
    }

    int nPrev = m_nSelected;
    if (nPrev == -1) {
        return;
    }

    m_nSelected = nPrev - nDir;
    if (m_nSelected < 0) {
        m_nSelected = 2;
    } else if (m_nSelected >= 3) {
        m_nSelected = 0;
    }

    if (m_anSlotIds[m_nSelected] == -1) {
        m_nSelected = nPrev;
        Rotate(-nDir);
        return;
    }

    for (int i = 0; i < 3; i++) {
        m_anSlotPos[i] = (m_anSlotPos[i] + nDir) % 3;
        if (m_anSlotPos[i] < 0) {
            m_anSlotPos[i] = 2;
        }

        m_aSlots[i].m_anim.AnimateRect(&m_aSlots[i].m_rcCurrent, &m_aTargetRects[m_anSlotPos[i]], 0.2f, 0, 1);

        if (m_anSlotPos[i] == 0) {
            m_aSlots[i].m_anim.AnimateAlpha(m_aSlots[i].m_anim.m_fAlpha, 1.0f, 0.1f, 0.2f, 0, 1);
            m_textBox.SetStrRef(g_pRules->m_pEntries[m_anSlotIds[i]].m_nStrRef);
            SUIRect rc = m_panel.m_rc;
            int nPad = m_padCtrl.GetPadding();
            int nH = m_heightCtrl.GetHeight(1);
            rc.w = nH + nPad * 2;
            m_panel.SetRect(&rc);
        } else {
            m_aSlots[i].m_anim.AnimateAlpha(m_aSlots[i].m_anim.m_fAlpha, 0.4f, -0.1f, 0.2f, 0, 1);
        }
    }
}
