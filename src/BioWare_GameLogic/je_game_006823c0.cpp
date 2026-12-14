// Function: je_game_006823c0
// Address:  0x006823c0 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:32:52.964Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006823c0
/*
 * Notes:
 * CMinigameController::StartFadeOut is a state-initialization method in BioWare_GameLogic.cpp (within the flyer/shooter minigame controller, called from 0x0068ccc0, 0x0068e320, and 0x00692ad0) that activates a timed fade-out transition with a caller-specified duration.
 * 
 * Parameters and layout: uses __thiscall with the CMinigameController pointer in ECX and float fDuration at [esp+0x4]. Within the controller struct, offset +0x314 holds bool m_bFadeActive (1 byte followed by 3 alignment padding bytes), +0x318 holds float m_fFadeDuration, +0x31C holds float m_fFadeElapsed, and +0x320 holds float m_fFadeAlpha.
 * 
 * Algorithm and invariants: unconditionally enables the fade state (m_bFadeActive = true), stores fDuration at +0x318 without clamping or validating non-zero values, resets m_fFadeElapsed to 0.0f, and initializes m_fFadeAlpha to 1.0f (0x3F800000). Calling it while a fade is already active restarts the transition cleanly from full opacity.
 * 
 * Codegen: compiled as a 40-byte leaf __thiscall (ret 0x4, zero stack frame, no callee-saved registers). MSVC 7.1 transfers fDuration via integer EAX and writes the IEEE-754 bit patterns for 0.0f (0x0) and 1.0f (0x3F800000) directly with immediate MOV instructions, avoiding x87 FPU instructions altogether.
 */

#include "je_common.h"

class CMinigameController {
public:
    uint8_t m_pad00[0x314];
    bool m_bFadeActive;
    uint8_t m_pad315[3];
    float m_fFadeDuration;
    float m_fFadeElapsed;
    float m_fFadeAlpha;

    void StartFadeOut(float fDuration);
};

void CMinigameController::StartFadeOut(float fDuration) {
    m_bFadeActive = true;
    m_fFadeDuration = fDuration;
    m_fFadeElapsed = 0.0f;
    m_fFadeAlpha = 1.0f;
}
