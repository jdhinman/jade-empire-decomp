// Function: je_game_00412720
// Address:  0x00412720 (199 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:58:35.776Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00412720
/*
 * Notes:
 * CCameraColorController::UpdateTintBlend (0x00412720, 199 B) performs exponential-smoothing linear interpolation of three camera/post-process float channels (stored at +0xA8, +0xAC, +0xB0) toward target values (+0x98, +0x9C, +0xA0) using blend factor m_fBlendRate (+0x58).
 * 
 * Parameters & Layout:
 * - this (CCameraColorController*): m_fBlendRate (+0x58), m_bUseDefaultTint (+0x94), target channels m_fTargetR/G/B (+0x98/+0x9C/+0xA0), current channels m_fCurrentR/G/B (+0xA8/+0xAC/+0xB0), and m_bOverrideLocked (+0xCC).
 * - fDeltaTime (float): unused 4-byte stack parameter (callee-cleaned ret 0x4).
 * - Global g_pAppManager (0x0076c924): reads flag m_bDialogActive at +0x48.
 * 
 * Algorithm & Side Effects:
 * 1. Checks if m_bUseDefaultTint != 0 and m_bOverrideLocked == 0.
 * 2. When active, initializes local targets fGoalG = m_fCurrentG and fGoalB = m_fCurrentB; if g_pAppManager->m_bDialogActive == 0, overrides them to fGoalG = 1.0f and fGoalB = 0.9f (0x3F666666), holding current G/B steady otherwise while still lerping R toward m_fTargetR.
 * 3. In the fallback branch, lerps all three channels directly toward (m_fTargetR, m_fTargetG, m_fTargetB) using the formula current = (target - current) * m_fBlendRate + current.
 * 
 * Codegen Notes:
 * - MSVC 7.1 allocates a 4-byte stack slot (push ecx) to spill fGoalB while keeping fGoalG on x87 ST(0), and tail-merges the final channel update (fsub [ecx+0xb0]; fmul [ecx+0x58]; fadd [ecx+0xb0]; fstp [ecx+0xb0]) across both branches via jmp, matching all 42 instructions byte-for-byte.
 */

#include "je_common.h"

class CAppManager {
public:
    uint8_t m_pad00[0x48];
    int m_bDialogActive; // +0x48
};

extern CAppManager* g_pAppManager;

class CCameraColorController {
public:
    uint8_t m_pad00[0x58];
    float m_fBlendRate;      // +0x58
    uint8_t m_pad5C[0x38];
    int m_bUseDefaultTint;   // +0x94
    float m_fTargetR;        // +0x98
    float m_fTargetG;        // +0x9C
    float m_fTargetB;        // +0xA0
    uint32_t m_nPadA4;
    float m_fCurrentR;       // +0xA8
    float m_fCurrentG;       // +0xAC
    float m_fCurrentB;       // +0xB0
    uint8_t m_padB4[0x18];
    int m_bOverrideLocked;   // +0xCC

    void UpdateTintBlend(float fDeltaTime);
};

void CCameraColorController::UpdateTintBlend(float fDeltaTime) {
    if (m_bUseDefaultTint != 0 && m_bOverrideLocked == 0) {
        float fGoalG = m_fCurrentG;
        float fGoalB = m_fCurrentB;
        if (g_pAppManager->m_bDialogActive == 0) {
            fGoalG = 1.0f;
            fGoalB = 0.9f;
        }
        m_fCurrentR = (m_fTargetR - m_fCurrentR) * m_fBlendRate + m_fCurrentR;
        m_fCurrentG = (fGoalG - m_fCurrentG) * m_fBlendRate + m_fCurrentG;
        m_fCurrentB = (fGoalB - m_fCurrentB) * m_fBlendRate + m_fCurrentB;
    } else {
        m_fCurrentR = (m_fTargetR - m_fCurrentR) * m_fBlendRate + m_fCurrentR;
        m_fCurrentG = (m_fTargetG - m_fCurrentG) * m_fBlendRate + m_fCurrentG;
        m_fCurrentB = (m_fTargetB - m_fCurrentB) * m_fBlendRate + m_fCurrentB;
    }
}
