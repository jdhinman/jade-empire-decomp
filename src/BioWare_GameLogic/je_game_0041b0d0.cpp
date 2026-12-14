// Function: je_game_0041b0d0
// Address:  0x0041b0d0 (178 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:12:13.697Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041b0d0
/*
 * Notes:
 * CGameCameraController::StartZoomTransition (0x0041b0d0, BioWare_GameLogic.cpp) initiates a camera field-of-view / zoom transition over a specified duration, or applies the delta immediately when the duration is non-positive.
 * 
 * Parameters and Calling Convention:
 * - __thiscall on CGameCameraController* (ECX); takes four stack arguments (ret 0x10): fDelta (float), fDuration (float), bResetPrevious (int), and nEaseMode (int). Called by 0x00499910.
 * 
 * Struct Offsets and Algorithm:
 * 1. Tests fDuration <= 0.0f. When true, reads the current value from m_pCamera (+0x38) via virtual GetFieldOfView (vtable +0x58), subtracts fDelta, writes the result via virtual SetFieldOfView (vtable +0x54), zeroes m_fZoomRemaining (+0x1a8), and returns.
 * 2. Otherwise initializes the transition block at +0x1a8..+0x1bc: m_fZoomRemaining (+0x1a8) = fDuration, m_fZoomVelocity (+0x1ac) = -(fDelta / fDuration), m_nZoomEaseMode (+0x1b0) = nEaseMode, m_fZoomDuration (+0x1b4) = fDuration, m_fZoomAcceleration (+0x1b8) = -(fDelta / (fDuration * fDuration * 0.25f)), and m_fZoomElapsed (+0x1bc) = 0.0f.
 * 3. If bResetPrevious is non-zero, calls ClearTransitionFlag(0x40) (0x00419990).
 * 4. Saves m_nStateFlags (+0xd0) into m_nPrevStateFlags (+0xcc) and sets bit 0x40 in m_nStateFlags.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) emits fcomp 0.0f + test ah, 0x41 + jp for fDuration <= 0.0f, hoists cmp [esp+0x10], 0 ahead of the x87 arithmetic so flags survive across the fdiv/fmul/fdivr/fchs stores before je, and uses or al, 0x40 to set the active transition bit.
 */

#include "je_common.h"

class CAuroraCamera {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20();
    virtual void SetFieldOfView(float fValue);
    virtual float GetFieldOfView();
};

class CGameCameraController {
public:
    unsigned char m_pad000[0x38];
    CAuroraCamera* m_pCamera;
    unsigned char m_pad03c[0x90];
    uint32_t m_nPrevStateFlags;
    uint32_t m_nStateFlags;
    unsigned char m_pad0d4[0xd4];
    float m_fZoomRemaining;
    float m_fZoomVelocity;
    int32_t m_nZoomEaseMode;
    float m_fZoomDuration;
    float m_fZoomAcceleration;
    float m_fZoomElapsed;

    void ClearTransitionFlag(int nFlag);
    void StartZoomTransition(float fDelta, float fDuration, int bResetPrevious, int nEaseMode);
};

void CGameCameraController::StartZoomTransition(float fDelta, float fDuration, int bResetPrevious, int nEaseMode) {
    if (fDuration <= 0.0f) {
        m_pCamera->SetFieldOfView(m_pCamera->GetFieldOfView() - fDelta);
        m_fZoomRemaining = 0.0f;
        return;
    }

    m_fZoomRemaining = fDuration;
    m_fZoomVelocity = -(fDelta / fDuration);
    m_nZoomEaseMode = nEaseMode;
    m_fZoomDuration = fDuration;
    m_fZoomAcceleration = -(fDelta / (fDuration * fDuration * 0.25f));
    m_fZoomElapsed = 0.0f;

    if (bResetPrevious != 0) {
        ClearTransitionFlag(0x40);
    }

    m_nPrevStateFlags = m_nStateFlags;
    m_nStateFlags |= 0x40;
}
