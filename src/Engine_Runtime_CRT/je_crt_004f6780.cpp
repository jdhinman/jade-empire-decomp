// Function: je_crt_004f6780
// Address:  0x004f6780 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:51:19.046Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f6780
/*
 * Notes:
 * Subsystem: Idle/orbit camera behavior state machine (Engine_Runtime_CRT / CCameraIdleBehavior).
 * Role: CCameraIdleBehavior::UpdateBehavior(float fDeltaTime, int nUnused) advances either the active orbit mode or the idle camera update, transitioning into randomized orbit mode when the camera is unlocked and its pitch angle drops to or below -0.75 radians.
 * Parameters and struct layout:
 * - this (ecx): CCameraIdleBehavior with m_bOrbitActive (+0x40), m_fOrbitAngle (+0x44), m_bOrbitLocked (+0x54), and m_fPitchAngle (+0x64).
 * - fDeltaTime ([esp+0x04]): frame elapsed time; nUnused ([esp+0x08]): unused 4-byte stack argument (ret 0x8).
 * Algorithm and edge cases:
 * If m_bOrbitActive (+0x40) is non-zero, invokes UpdateOrbit(fDeltaTime) (discarding its float return value via fstp st(0)) and returns. Otherwise calls UpdateIdle(fDeltaTime); if m_bOrbitLocked (+0x54) is 0 and m_fPitchAngle (+0x64) <= -0.75f, sets m_bOrbitActive = 1 and initializes m_fOrbitAngle to a uniform random angle in [0, 2*PI) via `(float)rand() * (1.0f / 32768.0f) * 6.2831854820251465f`.
 * Modding hooks and codegen details:
 * Camera mods wanting to disable or tune automatic idle camera orbiting can adjust m_bOrbitLocked (+0x54) or the -0.75f pitch threshold. MSVC 7.1 reuses dead parameter slot [esp+0x08] for the `fild` conversion of `rand()` and emits `fcomp -0.75f; fnstsw ax; test ah, 0x41; jp` for `<= -0.75f`.
 */

#include "je_common.h"

extern "C" int __cdecl rand(void);

class CCameraIdleBehavior {
public:
    unsigned char m_pad00[0x40];
    int m_bOrbitActive;
    float m_fOrbitAngle;
    unsigned char m_pad48[0xc];
    int m_bOrbitLocked;
    unsigned char m_pad58[0xc];
    float m_fPitchAngle;

    float UpdateOrbit(float fDeltaTime);
    void UpdateIdle(float fDeltaTime);
    void UpdateBehavior(float fDeltaTime, int nUnused);
};

void CCameraIdleBehavior::UpdateBehavior(float fDeltaTime, int nUnused) {
    if (m_bOrbitActive != 0) {
        UpdateOrbit(fDeltaTime);
        return;
    }
    UpdateIdle(fDeltaTime);
    if (m_bOrbitLocked == 0 && m_fPitchAngle <= -0.75f) {
        m_bOrbitActive = 1;
        m_fOrbitAngle = ((float)rand() / 32768.0f) * 6.2831854820251465f;
    }
}
