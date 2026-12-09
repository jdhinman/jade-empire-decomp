// Function: je_crt_00582d10
// Address:  0x00582d10 (218 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:55:15.407Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00582d10
/*
 * Notes:
 * Updates a timed GUI slide/credits panel (`CGuiSlidePanel::Update`), advancing slides when the 64-bit engine clock passes the scheduled tick and triggering a screen fade four seconds before the final slide ends.
 * 
 * Subsystem & Key Offsets:
 * - `__thiscall void CGuiSlidePanel::Update(float fDelta)` (`Engine_Runtime_CRT.cpp`, `ret 0x4`).
 * - Calls base `CGuiPanelBase::UpdatePanel` (`0x0051c9c0`), `CGuiSlidePanel::AdvanceSlide` (`0x00582b40`), and `CScreenFader::StartFade` (`0x00669280`).
 * - Globals: `uint64_t g_nCurrentTick` (`0x0076c918`/`0x0076c91c`), `CAppTiming* g_pAppTiming` (`0x0076c924`, `float m_fTickDuration` at `+0x20`), and `CScreenFader* g_pScreenFader` (`0x0076c92c`).
 * - Fields on `this`: `+0xd4` `int m_nCurrentSlide`, `+0xd8` `uint64_t m_nNextSlideTick`, `+0xe4` `int m_bFadeTriggered`, `+0xe8` `CSlideContainerEmbedded* m_pSlides` (whose embedded `m_list` at `+0x1c` exposes virtual `GetCount()` at vtable `+0x8`).
 * 
 * Algorithm & Side Effects:
 * 1. Updates the base panel with `fDelta`.
 * 2. If `g_nCurrentTick > m_nNextSlideTick` (unsigned 64-bit compare), increments `m_nCurrentSlide`, calls `AdvanceSlide()`, and returns.
 * 3. Otherwise, if `m_nCurrentSlide == m_pSlides->m_list.GetCount() - 1`, computes `nFadeLead = (int)(1.0f / g_pAppTiming->m_fTickDuration) * 4`. When `g_nCurrentTick > m_nNextSlideTick - nFadeLead` and `!m_bFadeTriggered`, triggers `g_pScreenFader->StartFade(0, 0, 1)` and sets `m_bFadeTriggered = 1`.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 `/G7` tuning, `(int)(1.0f / m_fTickDuration)` emits inline x87 rounding-control switching (`fnstcw; or ah, 0xc; fldcw; fistp; fldcw`) followed by two `add eax, eax` shifts (`* 4`) and `cdq` sign-extension into the 64-bit subtraction (`sub`/`sbb`), matching all 62 instructions exactly.
 */

#include "je_common.h"

struct CSlideContainerEmbedded {
    uint8_t m_pad00[0x1c];
    struct CInnerList {
        virtual void Method0();
        virtual void Method1();
        virtual int GetCount();
    } m_list;
};

struct CAppTiming {
    uint8_t m_pad00[0x20];
    float m_fTickDuration;
};

struct CScreenFader {
    void StartFade(int nParam1, int nParam2, int nFlag);
};

extern uint64_t g_nCurrentTick;
extern CAppTiming* g_pAppTiming;
extern CScreenFader* g_pScreenFader;

struct CGuiPanelBase {
    void UpdatePanel(float fDelta);
};

struct CGuiSlidePanel : public CGuiPanelBase {
    uint8_t m_pad00[0xd4];
    int m_nCurrentSlide;
    uint64_t m_nNextSlideTick;
    uint8_t m_padE0[4];
    int m_bFadeTriggered;
    CSlideContainerEmbedded* m_pSlides;

    void AdvanceSlide();
    void Update(float fDelta);
};

void CGuiSlidePanel::Update(float fDelta) {
    CGuiPanelBase::UpdatePanel(fDelta);

    if (g_nCurrentTick > m_nNextSlideTick) {
        ++m_nCurrentSlide;
        AdvanceSlide();
        return;
    }

    if (m_nCurrentSlide == m_pSlides->m_list.GetCount() - 1) {
        int nFadeLead = (int)(1.0f / g_pAppTiming->m_fTickDuration) * 4;
        if (g_nCurrentTick > m_nNextSlideTick - nFadeLead && !m_bFadeTriggered) {
            g_pScreenFader->StartFade(0, 0, 1);
            m_bFadeTriggered = 1;
        }
    }
}
