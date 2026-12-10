// Function: je_crt_0052b420
// Address:  0x0052b420 (306 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:10:59.488Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052b420
/*
 * Notes:
 * CGuiFadePanel::StartFade initiates a full-screen fade-in or fade-out overlay transition with configurable color, starting alpha, and duration, notifying the active world camera controller and recording the transition start timestamp in milliseconds.
 * 
 * Parameters and key struct offsets:
 * - `this` (`CGuiFadePanel*`, `ecx`):
 *   - `vtable+0x3c`: `SetHighlightMode(int32_t bEnabled)` invoked with `(m_nPanelFlags >> 1) & 1`.
 *   - `+0x48`: `uint32_t m_nPanelFlags`.
 *   - `+0x54..+0x5c`: `CVector m_vFadeColor` (RGB color copied from `vColor`).
 *   - `+0xd0`: `int32_t m_nFadeState` (`0` for fade-in, `1` for fade-out).
 *   - `+0xd4`: `float m_fStartAlpha`, `+0xd8`: `float m_fDuration`, `+0xdc`: `float m_fStepInterval` (initialized to `0.1f`).
 *   - `+0xe0`: `int32_t m_bFadeIn`, `+0xe8`: `uint32_t m_nStartTimeMs`.
 * - Arguments (`ret 0x18`): `int32_t bFadeIn`, `float fStartAlpha`, `float fDuration`, `CVector vColor` (passed by value, 12 bytes).
 * - Global `g_pAppManager` (`0x76c924`): `m_pWorld` (`+0xa0`, `GetCamera()`) and `m_pTimer` (`+0xd4`, `GetMicroseconds()` returning `uint64_t`).
 * 
 * Algorithm and codegen notes:
 * - Copies `vColor` to `m_vFadeColor`. If `fDuration == 0.0f` (`fld 0.0f; fld fDuration; fucompp; test ah, 0x44; jp`), immediately snaps alpha via `SetAlpha(bFadeIn ? 0.0f : 1.0f)`.
 * - Dispatches on `bFadeIn`: notifies `CCameraController::OnFadeIn()` or `OnFadeOut()` when `m_pWorld && m_pWorld->GetCamera()` is non-null, sets `m_nFadeState` (`0` or `1`), and calls `SetHighlightMode`.
 * - Stores transition parameters, sets `m_fStepInterval = 0.1f`, and converts `m_pTimer->GetMicroseconds() / 1000` via unsigned 64-bit division (`__aulldiv`) into `m_nStartTimeMs`.
 */

#include "je_common.h"

struct CVector {
    float x;
    float y;
    float z;
};

class CCameraController {
public:
    void OnFadeIn();
    void OnFadeOut();
};

class CWorldManager {
public:
    CCameraController* GetCamera();
};

class CHighResTimer {
public:
    uint64_t GetMicroseconds();
};

class CAppManager {
public:
    uint8_t m_pad00[0xa0];
    CWorldManager* m_pWorld;
    uint8_t m_padA4[0x30];
    CHighResTimer* m_pTimer;
};

extern CAppManager* g_pAppManager;

class CGuiFadePanel {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {}
    virtual void SetHighlightMode(int32_t bEnabled) {}

    uint8_t m_pad04[0x44];
    uint32_t m_nPanelFlags;
    uint8_t m_pad4C[0x08];
    CVector m_vFadeColor;
    uint8_t m_pad60[0x70];
    int32_t m_nFadeState;
    float m_fStartAlpha;
    float m_fDuration;
    float m_fStepInterval;
    int32_t m_bFadeIn;
    uint32_t m_nFieldE4;
    uint32_t m_nStartTimeMs;

    void SetAlpha(float fAlpha);
    void StartFade(int32_t bFadeIn, float fStartAlpha, float fDuration, CVector vColor);
};

void CGuiFadePanel::StartFade(int32_t bFadeIn, float fStartAlpha, float fDuration, CVector vColor) {
    m_vFadeColor = vColor;

    if (fDuration == 0.0f) {
        if (bFadeIn) {
            SetAlpha(0.0f);
        } else {
            SetAlpha(1.0f);
        }
    }

    if (bFadeIn) {
        if (g_pAppManager->m_pWorld && g_pAppManager->m_pWorld->GetCamera()) {
            g_pAppManager->m_pWorld->GetCamera()->OnFadeIn();
        }
        m_nFadeState = 0;
        SetHighlightMode((m_nPanelFlags >> 1) & 1);
    } else {
        if (g_pAppManager->m_pWorld && g_pAppManager->m_pWorld->GetCamera()) {
            g_pAppManager->m_pWorld->GetCamera()->OnFadeOut();
        }
        m_nFadeState = 1;
        SetHighlightMode((m_nPanelFlags >> 1) & 1);
    }

    m_fStartAlpha = fStartAlpha;
    m_fDuration = fDuration;
    m_bFadeIn = bFadeIn;
    m_fStepInterval = 0.1f;
    m_nStartTimeMs = (uint32_t)(g_pAppManager->m_pTimer->GetMicroseconds() / 1000);
}
