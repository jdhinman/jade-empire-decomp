// Function: je_game_00412bf0
// Address:  0x00412bf0 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:27:00.190Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00412bf0
/*
 * Notes:
 * CCameraElevationCheck::ShouldAdjustElevation (0x00412bf0, 147 bytes) evaluates whether the vertical height separation between two tracked actors warrants a camera elevation adjustment when the camera angle is below 45 degrees.
 * 
 * Parameters & Key Fields:
 * - this (CCameraElevationCheck*): Camera controller helper with:
 *   - m_pCamera (+0x08): CCameraState* holding m_fPitchAngle (+0xa4, float).
 *   - m_pActorA (+0x18) and m_pActorB (+0x1c): Pair of CCombatActor* instances providing GetPosition() (0x004123d0) and virtual IsInvertedElevation() (vtable +0x28).
 * 
 * Algorithm & Side Effects:
 * 1. Verifies m_pActorA != NULL, m_pActorB != NULL, and m_pCamera->m_fPitchAngle < 45.0f; otherwise returns 0.
 * 2. Reads the Z coordinate (+0x08) from both actors' positions.
 * 3. Computes fDelta = (fZA - fZB) if m_pActorA->IsInvertedElevation() returns non-zero, else (fZB - fZA).
 * 4. Returns 1 if fDelta > 0.1f or fDelta < -0.4f; otherwise returns 0.
 * 
 * Compiler & Codegen Notes:
 * - Keeps edi=0 for the m_pActorB NULL check and the return-0 path; keeps fDelta on x87 ST(0) across both the 0.1f (fcom + test ah, 0x41; je) and -0.4f (fcomp + test ah, 0x5; jnp) threshold comparisons, popping ST(0) via fstp st(0) on the first branch.
 */

#include "je_common.h"

struct CCameraState {
    unsigned char m_pad00[0xA4];
    float m_fPitchAngle;
};

class CCombatActor {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24();
    virtual int IsInvertedElevation();

    Vector3* GetPosition();
};

class CCameraElevationCheck {
public:
    unsigned char m_pad00[0x08];
    CCameraState* m_pCamera;
    unsigned char m_pad0C[0x0C];
    CCombatActor* m_pActorA;
    CCombatActor* m_pActorB;

    int ShouldAdjustElevation();
};

int CCameraElevationCheck::ShouldAdjustElevation() {
    int nRet = 0;
    if (m_pActorA != 0 && m_pActorB != 0 && m_pCamera->m_fPitchAngle < 45.0f) {
        float fZA = m_pActorA->GetPosition()->z;
        float fZB = m_pActorB->GetPosition()->z;
        float fDelta;
        if (m_pActorA->IsInvertedElevation()) {
            fDelta = fZA - fZB;
        } else {
            fDelta = fZB - fZA;
        }
        if (fDelta > 0.1f || fDelta < -0.4f) {
            nRet = 1;
        }
    }
    return nRet;
}
