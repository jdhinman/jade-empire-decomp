// Function: je_crt_0066d3a0
// Address:  0x0066d3a0 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:02:28.850Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066d3a0
/*
 * Notes:
 * CForceFeedbackController::Resume (Engine_Runtime_CRT.cpp, VA 0x0066d3a0, 71 bytes) re-enables the controller state and synchronizes any pending motor intensity update to the underlying hardware output when not suspended.
 * 
 * Parameters and key struct fields (this in ECX):
 * - +0x000 (uint32_t m_bEnabled): active flag unconditionally set to 1 on entry.
 * - +0x29c (float m_fScale): intensity scale/timer threshold compared against 0.0f before driving non-zero output.
 * - +0x2a8 (uint16_t m_nCurrentIntensity): last applied 16-bit motor intensity.
 * - +0x2aa (uint16_t m_nTargetIntensity): requested target 16-bit motor intensity.
 * - +0x304 (uint32_t m_bSuspended): suspension flag; when non-zero, hardware updates are suppressed.
 * 
 * Algorithm and side effects:
 * Sets m_bEnabled = 1 and returns early if m_bSuspended is non-zero. Otherwise compares m_nTargetIntensity against m_nCurrentIntensity; if they differ, updates m_nCurrentIntensity to m_nTargetIntensity and calls SetMotorIntensity(0, m_nTargetIntensity) (callee 0x0066cfa0) whenever the target is zero or m_fScale >= 0.0f.
 * 
 * Edge cases and codegen notes:
 * Zero intensity always bypasses the m_fScale >= 0.0f check so motors can be turned off even with a negative scale. Under MSVC 7.1 /O2, the 16-bit target stays in DX across the comparison and store, then is pushed as EDX for the uint16_t parameter, and the float check compiles to fld + fcomp 0.0f + fnstsw ax + test ah, 1 + jne.
 */

#include "je_common.h"

class CForceFeedbackController {
public:
    uint32_t m_bEnabled;
    unsigned char m_pad0004[0x298];
    float m_fScale;
    unsigned char m_pad02a0[0x8];
    uint16_t m_nCurrentIntensity;
    uint16_t m_nTargetIntensity;
    unsigned char m_pad02ac[0x58];
    uint32_t m_bSuspended;

    void SetMotorIntensity(uint32_t nMotorIndex, uint16_t nIntensity);
    void Resume();
};

void CForceFeedbackController::Resume() {
    m_bEnabled = 1;
    if (m_bSuspended != 0) {
        return;
    }
    if (m_nTargetIntensity != m_nCurrentIntensity) {
        m_nCurrentIntensity = m_nTargetIntensity;
        if (m_nTargetIntensity == 0 || m_fScale >= 0.0f) {
            SetMotorIntensity(0, m_nTargetIntensity);
        }
    }
}
