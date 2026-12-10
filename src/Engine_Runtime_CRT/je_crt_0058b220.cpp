// Function: je_crt_0058b220
// Address:  0x0058b220 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:39:58.662Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b220
/*
 * Notes:
 * Subsystem: GUI Widget Pulse Animation Controller (`CGuiHighlightWidget::UpdatePulse`, Engine_Runtime_CRT.cpp).
 * Role: Monitors a widget's pulse scale/alpha value (`+0x5b0`) and, whenever it drops to or below `0.3f`, queues a two-phase fade-in (`0.31f -> 1.0f`) and delayed fade-out (`1.0f -> 0.3f` after `5.0f` seconds) keyframe sequence on its embedded animation channel (`+0x508`), resets `m_fPulseScale` to `0.31f`, and delegates to `CGuiWidgetBase::Update(fDeltaTime)`.
 * 
 * Parameters & Key Struct Offsets (`CGuiHighlightWidget*` in `ecx`, `ret 0x4`):
 * - `+0x508`: `CGuiAnimChannel m_animChannel` (`AddKey` at `0x52a640`).
 * - `+0x5b0`: `float m_fPulseScale` (compared `<= 0.3f` via `fcomp 0x6e2210; fnstsw ax; test ah, 0x41; jp`).
 * - `fDeltaTime` (`float`, `[esp+0x4]`): frame delta forwarded to `CGuiWidgetBase::Update` (`0x51c9c0`).
 * 
 * Algorithm & Modding Hooks:
 * When `m_fPulseScale <= 0.3f`, enqueues two `0.5f`-second interpolation ramps (`0.31 -> 1.0` immediately and `1.0 -> 0.3` with `5.0f` delay and loop flag `1`, step `0.01f`), bumps `m_fPulseScale = 0.31f` (`0x3e9eb852`) so the trigger does not re-fire next frame, and calls `CGuiWidgetBase::Update(fDeltaTime)`. Modders adjusting UI pulse brightness or cadence can patch the `0.3f`/`0.31f`/`5.0f` float constants here.
 */

class CGuiAnimChannel {
public:
    void AddKey(float fStart, float fEnd, float fStep, float fDuration, float fDelay, int bLoop);
};

class CGuiWidgetBase {
public:
    void Update(float fDeltaTime);
};

class CGuiHighlightWidget : public CGuiWidgetBase {
public:
    unsigned char m_pad00[0x508];
    CGuiAnimChannel m_animChannel;    // +0x508
    unsigned char m_pad509[0xa7];
    float m_fPulseScale;              // +0x5b0

    void UpdatePulse(float fDeltaTime);
};

void CGuiHighlightWidget::UpdatePulse(float fDeltaTime) {
    if (m_fPulseScale <= 0.3f) {
        m_animChannel.AddKey(0.31f, 1.0f, 0.01f, 0.5f, 0.0f, 0);
        m_animChannel.AddKey(1.0f, 0.3f, 0.01f, 0.5f, 5.0f, 1);
        m_fPulseScale = 0.31f;
    }
    CGuiWidgetBase::Update(fDeltaTime);
}
