// Function: je_render_0052b630
// Address:  0x0052b630 (544 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:00:54.093Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0052b630
/*
 * Notes:
 * Purpose: Per-frame update method for the full-screen fade overlay UI element (Aurora_Renderer_D3D9.cpp). It delegates to its base UI update (je_ui_0051b920), queries the engine high-resolution microsecond timer via g_pApp->m_pTimer (AppContext+0xd4, je_render_004a5750) divided by 1000 for millisecond delta tracking, and checks whether GUI panel 0x43 (via m_pGuiManager at +0x28, vtable+0x00, then je_crt_0055d9f0) blocks fade rendering. If blocked, it hides the overlay via vtable+0x3c(0) and clears m_bActive (+0x78); otherwise it shows the overlay via vtable+0x3c(1), sets m_bActive (+0x78) to 1, and advances the fade state machine. Key struct offsets on FadeOverlay: +0x00 vptr (SetVisible at +0x3c), +0x28 GuiManager*, +0x50 float m_fCurrentAlpha, +0x54 Vector3 m_vFadeColor, +0x78 int m_bActive, +0xd4 float m_fFadeDelay, +0xd8 float m_fFadeDuration, +0xdc float m_fFadeElapsed, +0xe0 int m_bFadeIn, +0xe4 int m_bQueueFadeIn, +0xe8 uint32_t m_nLastTimeMs. Global AppContext holds FadeListener* at +0xb4 (notified on fade-in completion via je_crt_0055feb0) and TimerObj* at +0xd4. ABI/codegen notes: __thiscall with one 32-bit stack argument (ret 0x4) whose dead slot at [esp+0xc] is reused by MSVC .NET 2003 (/O2 /Oy) for both the unsigned-int-to-float fild conversion and fDelta/fAlpha spills. Evaluating the completion check into a bool local prevents MSVC from inverting the finished vs active branches; inlined MaxFloat(0.0f, 1.0f - ratio) and MinFloat(1.0f, ratio) enable cross-branch CSE of (elapsed - delay) / duration on x87 ST(0) with fsubr and fcomp st(1). Edge cases: frame deltas >= 5.0f seconds are ignored to prevent loading-screen hitches from skipping fades; alpha is monotonically clamped against m_fCurrentAlpha (min during fade-in, max during fade-out) to prevent visual popping; queued fade-ins clear m_bQueueFadeIn before invoking StartFade with Vector3 passed by value.
 */

#include "je_common.h"

struct TimerObj {
    uint64_t GetTimeMicrosec();
};

struct FadeListener {
    void OnFadeComplete();
};

struct AppContext {
    uint8_t pad0[0xb4];
    FadeListener* m_pFadeListener;
    uint8_t pad1[0x1c];
    TimerObj* m_pTimer;
};

extern AppContext* g_pApp;

struct GuiSubPanel {
    int IsBlockingFade();
};

struct GuiManager {
    virtual GuiSubPanel* GetPanel(int nPanelId);
};

static inline float MaxFloat(float a, float b) { return (a > b) ? a : b; }
static inline float MinFloat(float a, float b) { return (a < b) ? a : b; }

struct FadeOverlay {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void SetVisible(int bVisible);

    uint8_t pad0[0x24];
    GuiManager* m_pGuiManager;
    uint8_t pad1[0x24];
    float m_fCurrentAlpha;
    Vector3 m_vFadeColor;
    uint8_t pad2[0x18];
    int m_bActive;
    uint8_t pad3[0x58];
    float m_fFadeDelay;
    float m_fFadeDuration;
    float m_fFadeElapsed;
    int m_bFadeIn;
    int m_bQueueFadeIn;
    uint32_t m_nLastTimeMs;

    void BaseUpdate(int nArg);
    void StartFade(int bFadeIn, float fDelay, float fDuration, Vector3 vColor);
    void StopFade();
    void SetAlpha(float fAlpha);

    void sub_0052b630(int nArg);
};

void FadeOverlay::sub_0052b630(int nArg) {
    BaseUpdate(nArg);

    uint32_t nNowMs = (uint32_t)(g_pApp->m_pTimer->GetTimeMicrosec() / 1000ULL);
    uint32_t nDeltaMs = nNowMs - m_nLastTimeMs;
    m_nLastTimeMs = nNowMs;

    if (m_pGuiManager->GetPanel(0x43)->IsBlockingFade()) {
        SetVisible(0);
        m_bActive = 0;
        return;
    }

    SetVisible(1);
    m_bActive = 1;

    float fDelta = (float)nDeltaMs * 0.001f;
    bool bDone = (m_fFadeElapsed == 0.0f || m_fFadeElapsed > m_fFadeDelay + m_fFadeDuration);
    if (bDone) {
        if (m_bQueueFadeIn) {
            m_bQueueFadeIn = 0;
            StartFade(1, 0.0f, m_fFadeDuration, m_vFadeColor);
        } else if (m_bFadeIn) {
            StopFade();
            g_pApp->m_pFadeListener->OnFadeComplete();
        }
    } else if (m_fFadeElapsed > 0.0f) {
        if (fDelta < 5.0f) {
            m_fFadeElapsed += fDelta;
        }
        if (m_fFadeElapsed > m_fFadeDelay) {
            float fAlpha;
            if (m_bFadeIn) {
                fAlpha = MaxFloat(0.0f, 1.0f - (m_fFadeElapsed - m_fFadeDelay) / m_fFadeDuration);
                if (m_fCurrentAlpha < fAlpha) {
                    fAlpha = m_fCurrentAlpha;
                }
            } else {
                fAlpha = MinFloat(1.0f, (m_fFadeElapsed - m_fFadeDelay) / m_fFadeDuration);
                if (m_fCurrentAlpha > fAlpha) {
                    fAlpha = m_fCurrentAlpha;
                }
            }
            SetAlpha(fAlpha);
        }
    }
}
