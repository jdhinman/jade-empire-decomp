// Function: je_crt_005511d0
// Address:  0x005511d0 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:08:16.168Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005511d0
/*
 * Notes:
 * CGuiTimedPanel::Update (Engine_Runtime_CRT.cpp, VA 0x005511d0, 72 bytes) advances the per-frame update of a timed UI panel, delegating to the base CGuiPanel::Update and triggering a stage transition once its countdown timer expires.
 * 
 * Parameters and key struct fields (this in ECX):
 * - fDeltaTime ([esp+0x4], float): elapsed frame time in seconds, passed on to the base class and subtracted from the timer.
 * - +0x2cc (float m_fCountdownTimer): remaining duration in seconds before the next stage transition.
 * 
 * Algorithm and side effects:
 * Calls CGuiPanel::Update(fDeltaTime) (0x0051b920) to update child widgets and panel animations. Then checks whether m_fCountdownTimer > 0.0f; if active, subtracts fDeltaTime from m_fCountdownTimer and stores the result back to +0x2cc. If the updated m_fCountdownTimer <= 0.0f, invokes AdvanceStage() (0x00550f30), which increments the panel stage counter at +0xd4.
 * 
 * Edge cases and codegen notes:
 * When m_fCountdownTimer is already <= 0.0f on entry, it is neither decremented nor re-triggered, preventing repeated AdvanceStage() calls. Under MSVC 7.1 /O2, the outer > 0.0f check emits fcomp 0.0f / test ah, 0x41 / jne, while the inner <= 0.0f check reuses ST(0) after fst [esi+0x2cc] and emits fcomp 0.0f / test ah, 0x41 / jp.
 */

#include "je_common.h"

class CGuiPanel {
public:
    void Update(float fDeltaTime);
};

class CGuiTimedPanel : public CGuiPanel {
public:
    unsigned char m_pad0000[0x2cc];
    float m_fCountdownTimer;

    void AdvanceStage();
    void Update(float fDeltaTime);
};

void CGuiTimedPanel::Update(float fDeltaTime) {
    CGuiPanel::Update(fDeltaTime);
    if (m_fCountdownTimer > 0.0f) {
        m_fCountdownTimer -= fDeltaTime;
        if (m_fCountdownTimer <= 0.0f) {
            AdvanceStage();
        }
    }
}
