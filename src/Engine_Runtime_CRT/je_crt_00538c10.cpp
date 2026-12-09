// Function: je_crt_00538c10
// Address:  0x00538c10 (3704 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:16:44.338Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00538c10
/*
 * Notes:
 * CGuiCharSelectScreen::TransitionToMode (0x00538c10, 3,704 B) orchestrates the animated UI transition between the character overview screen (mode 0) and the detailed character selection view (mode 1) on the Jade Empire character selection screen.
 * 
 * Parameters & layout:
 * - this (ECX): CGuiCharSelectScreen containing embedded GUI controls and CGuiAnimator components: arrow controls m_ctrlArrowLeft (+0x0368, anim +0x03bc) and m_ctrlArrowRight (+0x0558, anim +0x05ac), top slots (+0x0f5c, +0x114c), m_dwControlFlags (+0x1510), 6 portrait slots (+0x16d4, stride 0x1f0, anim +0x50), 10 slot frames (+0x2274, stride 0x1f0), 3 header buttons (+0x37c4, stride 0x22c, anim +0x50), stat/detail panel animators (+0x3e98, +0x4278), 6 stat labels (+0x4770, stride 0x1f0), 4 action buttons (+0x534c, stride 0x22c), and CExoArrayList<CControlLayoutEntry> m_aControlLayouts (+0x5c4c, 0x18-byte entries with rect at +0x00..+0x0f, m_fOutDuration +0x10, m_fInDuration +0x14).
 * - nMode ([esp+0x4]): target mode (0 or 1); fDuration ([esp+0x8]): fade duration, clamped to 0.1f when < 0.0f.
 * 
 * Algorithm & side effects:
 * - Mode 0 fades out 15 detail-view controls (1.0f->0.0f, delay 0.05f) via CGuiAnimator::AnimateAlpha (0x0052a640), fades in 11 overview controls (0.0f->1.0f), animates 9 controls back to overview positions via AnimatePosition (0x0052a300, notably reusing layout index 9's m_fInDuration for header button 2), and sets bit 1 of m_dwControlFlags.
 * - Mode 1 reverses the fades, animates the 9 controls to detail positions using m_fOutDuration, snaps m_ctrlArrowLeft/Right rects via virtual SetRect (vtable +0x04) with layouts 3 and 5 before fading them in, and clears bit 1 of m_dwControlFlags.
 * 
 * Codegen:
 * - Force-inlining CExoArrayList::operator[] (exobase.h line 0x72b assert) and a two-case switch with right-to-left argument evaluation matches all 973 instructions including the EDI reuse of index 9.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CControlLayoutEntry {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
    float m_fOutDuration;
    float m_fInDuration;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    __forceinline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

class CGuiControlBase;

class CGuiAnimator {
public:
    void AnimatePosition(void* pControl, const CControlLayoutEntry* pTargetRect, float fDuration, int nMode, int nFlags);
    void AnimateAlpha(float fStartAlpha, float fEndAlpha, float fDelay, float fDuration, int nMode, int nFlags);
};

class CGuiArrowControl {
public:
    virtual void VFunc0();
    virtual void SetRect(const CControlLayoutEntry* pRect);

    unsigned char m_pad04[0x50];
    CGuiAnimator m_animator;
    unsigned char m_pad55[0x19B];

    __forceinline void ApplyRect(const CControlLayoutEntry* pRect) {
        SetRect(pRect);
    }
};

class CGuiPanel1F0 {
public:
    unsigned char m_pad00[0x50];
    CGuiAnimator m_animator;
    unsigned char m_pad51[0x19F];
};

class CGuiPanel1F0Alt {
public:
    unsigned char m_pad00[0x54];
    CGuiAnimator m_animator;
    unsigned char m_pad55[0x19B];
};

class CGuiButton22C {
public:
    unsigned char m_pad00[0x50];
    CGuiAnimator m_animator;
    unsigned char m_pad51[0x1DB];
};

class CGuiButton22CAlt {
public:
    unsigned char m_pad00[0x54];
    CGuiAnimator m_animator;
    unsigned char m_pad55[0x1D7];
};

class CGuiCharSelectScreen {
public:
    unsigned char m_pad0000[0x368];
    CGuiArrowControl m_ctrlArrowLeft;       // 0x0368 (anim 0x03bc)
    CGuiArrowControl m_ctrlArrowRight;      // 0x0558 (anim 0x05ac)
    unsigned char m_pad0748[0x7C0];
    CGuiPanel1F0Alt m_aTopSlots[2];         // 0x0f08 (anims 0x0f5c, 0x114c)
    unsigned char m_pad12E8[0x228];
    uint32_t m_dwControlFlags;              // 0x1510
    unsigned char m_pad1514[0x1C0];
    CGuiPanel1F0 m_aPortraitSlots[6];       // 0x16d4 (anims 0x1724..0x20d4)
    CGuiPanel1F0 m_aSlotFrames[10];         // 0x2274 (anims 0x22c4..0x3434)
    unsigned char m_pad35D4[0x1F0];
    CGuiButton22C m_aHeaderButtons[3];      // 0x37c4 (anims 0x3814, 0x3a40, 0x3c6c)
    unsigned char m_pad3E48[0x50];
    CGuiAnimator m_animStatPanel;           // 0x3e98
    unsigned char m_pad3E99[0x3DF];
    CGuiAnimator m_animDetailPanel;         // 0x4278
    unsigned char m_pad4279[0x4F7];
    CGuiPanel1F0Alt m_aStatLabels[6];       // 0x4770 (anims 0x47c4..0x5174)
    unsigned char m_pad5310[0x3C];
    CGuiButton22CAlt m_aActionButtons[4];   // 0x534c (anims 0x53a0..0x5a24)
    unsigned char m_pad5BFC[0x50];
    CExoArrayList<CControlLayoutEntry> m_aControlLayouts; // 0x5c4c

    void TransitionToMode(int nMode, float fDuration);
};

void CGuiCharSelectScreen::TransitionToMode(int nMode, float fDuration) {
    if (fDuration < 0.0f) {
        fDuration = 0.1f;
    }

    switch (nMode) {
        case 0:
            m_animStatPanel.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_animDetailPanel.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_ctrlArrowLeft.m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_ctrlArrowRight.m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[9].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aStatLabels[0].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aStatLabels[1].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aStatLabels[2].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aStatLabels[3].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aStatLabels[4].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aStatLabels[5].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aActionButtons[0].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aActionButtons[1].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aActionButtons[2].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aActionButtons[3].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);

            m_aSlotFrames[6].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[7].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[8].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aTopSlots[0].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aTopSlots[1].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[0].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[1].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[2].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[3].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[4].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[5].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);

            m_aHeaderButtons[0].m_animator.AnimatePosition(&m_aHeaderButtons[0], &m_aControlLayouts[6], m_aControlLayouts[7].m_fInDuration, 0, 0);
            m_aHeaderButtons[1].m_animator.AnimatePosition(&m_aHeaderButtons[1], &m_aControlLayouts[8], m_aControlLayouts[9].m_fInDuration, 0, 0);
            m_aHeaderButtons[2].m_animator.AnimatePosition(&m_aHeaderButtons[2], &m_aControlLayouts[10], m_aControlLayouts[9].m_fInDuration, 0, 0);
            m_aPortraitSlots[0].m_animator.AnimatePosition(&m_aPortraitSlots[0], &m_aControlLayouts[19], m_aControlLayouts[20].m_fInDuration, 0, 0);
            m_aPortraitSlots[1].m_animator.AnimatePosition(&m_aPortraitSlots[1], &m_aControlLayouts[21], m_aControlLayouts[22].m_fInDuration, 0, 0);
            m_aPortraitSlots[2].m_animator.AnimatePosition(&m_aPortraitSlots[2], &m_aControlLayouts[23], m_aControlLayouts[24].m_fInDuration, 0, 0);
            m_aPortraitSlots[3].m_animator.AnimatePosition(&m_aPortraitSlots[3], &m_aControlLayouts[13], m_aControlLayouts[14].m_fInDuration, 0, 0);
            m_aPortraitSlots[4].m_animator.AnimatePosition(&m_aPortraitSlots[4], &m_aControlLayouts[15], m_aControlLayouts[16].m_fInDuration, 0, 0);
            m_aPortraitSlots[5].m_animator.AnimatePosition(&m_aPortraitSlots[5], &m_aControlLayouts[17], m_aControlLayouts[18].m_fInDuration, 0, 0);

            m_dwControlFlags |= 2;
            break;

        case 1:
            m_aSlotFrames[6].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[7].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[8].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aTopSlots[0].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aTopSlots[1].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[0].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[1].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[2].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[3].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[4].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[5].m_animator.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0, 0);

            m_aHeaderButtons[0].m_animator.AnimatePosition(&m_aHeaderButtons[0], &m_aControlLayouts[7], m_aControlLayouts[6].m_fOutDuration, 0, 0);
            m_aHeaderButtons[1].m_animator.AnimatePosition(&m_aHeaderButtons[1], &m_aControlLayouts[9], m_aControlLayouts[8].m_fOutDuration, 0, 0);
            m_aHeaderButtons[2].m_animator.AnimatePosition(&m_aHeaderButtons[2], &m_aControlLayouts[11], m_aControlLayouts[10].m_fOutDuration, 0, 0);
            m_aPortraitSlots[0].m_animator.AnimatePosition(&m_aPortraitSlots[0], &m_aControlLayouts[20], m_aControlLayouts[19].m_fOutDuration, 0, 0);
            m_aPortraitSlots[1].m_animator.AnimatePosition(&m_aPortraitSlots[1], &m_aControlLayouts[22], m_aControlLayouts[21].m_fOutDuration, 0, 0);
            m_aPortraitSlots[2].m_animator.AnimatePosition(&m_aPortraitSlots[2], &m_aControlLayouts[24], m_aControlLayouts[23].m_fOutDuration, 0, 0);
            m_aPortraitSlots[3].m_animator.AnimatePosition(&m_aPortraitSlots[3], &m_aControlLayouts[14], m_aControlLayouts[13].m_fOutDuration, 0, 0);
            m_aPortraitSlots[4].m_animator.AnimatePosition(&m_aPortraitSlots[4], &m_aControlLayouts[16], m_aControlLayouts[15].m_fOutDuration, 0, 0);
            m_aPortraitSlots[5].m_animator.AnimatePosition(&m_aPortraitSlots[5], &m_aControlLayouts[18], m_aControlLayouts[17].m_fOutDuration, 0, 0);

            m_animStatPanel.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_animDetailPanel.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aSlotFrames[9].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aStatLabels[0].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aStatLabels[1].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aStatLabels[2].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aStatLabels[3].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aStatLabels[4].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aStatLabels[5].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aActionButtons[0].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aActionButtons[1].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aActionButtons[2].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_aActionButtons[3].m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);

            m_ctrlArrowLeft.ApplyRect(&m_aControlLayouts[3]);
            m_ctrlArrowRight.ApplyRect(&m_aControlLayouts[5]);

            m_ctrlArrowLeft.m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);
            m_ctrlArrowRight.m_animator.AnimateAlpha(0.0f, 1.0f, 0.05f, fDuration, 0, 0);

            m_dwControlFlags &= ~2;
            break;
    }
}
