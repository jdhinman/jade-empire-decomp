// Function: je_game_00687ce0
// Address:  0x00687ce0 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:55:22.981Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687ce0
/*
 * Notes:
 * CSteeringController::UpdateSteering (0x00687CE0, 107 bytes, BioWare_GameLogic.cpp) snaps an actor's position to its path-follower target when the steering blend weight reaches zero, then delegates to base steering update.
 * 
 * Parameters & Layout:
 * - this (CSteeringController*): navigation/steering controller holding CNavActor* m_pActor (+0x10), CPathFollower* m_pPathFollower (+0xE0), and CPathBlendState* m_pBlendState (+0xEC).
 * - fDeltaTime (float): frame step passed on stack (ret 0x4) and forwarded to UpdateBaseSteering (0x00685B00).
 * - CPathBlendState: stores float m_fBlendWeight at offset +0x0C.
 * - CNavActor: vtable slot +0x9C (SetWorldPosition(CVector3)) accepts a 12-byte CVector3 by value and returns a 12-byte CVector3 via hidden sret pointer.
 * 
 * Algorithm & Side Effects:
 * Compares m_pBlendState->m_fBlendWeight (+0x0C) against 0.0f (0x006E1848) via fucompp. When equal to zero, calls m_pPathFollower->GetTargetPosition() (0x00685C00, returning CVector3 via hidden stack buffer [esp+0x8]) and passes the 12-byte vector by value to m_pActor->SetWorldPosition (vtable +0x9C, discarding the sret temporary at [esp+0x20]). Unconditionally finishes by invoking UpdateBaseSteering(fDeltaTime) (0x00685B00).
 * 
 * Modding & Codegen Notes:
 * Handles zero-blend path-snap transitions during scripted or AI navigation. Both GetTargetPosition and SetWorldPosition returning CVector3 by value accounts for the 0x18-byte (two 12-byte sret buffers) stack frame.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CPathBlendState {
    unsigned char m_pad00[0x0C];
    float m_fBlendWeight;
};

class CPathFollower {
public:
    CVector3 GetTargetPosition();
};

class CNavActor {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0;
    virtual void Pad03() = 0; virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual void Pad06() = 0; virtual void Pad07() = 0; virtual void Pad08() = 0;
    virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0;
    virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual void Pad18() = 0; virtual void Pad19() = 0; virtual void Pad20() = 0;
    virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0;
    virtual void Pad27() = 0; virtual void Pad28() = 0; virtual void Pad29() = 0;
    virtual void Pad30() = 0; virtual void Pad31() = 0; virtual void Pad32() = 0;
    virtual void Pad33() = 0; virtual void Pad34() = 0; virtual void Pad35() = 0;
    virtual void Pad36() = 0; virtual void Pad37() = 0; virtual void Pad38() = 0;
    virtual CVector3 SetWorldPosition(CVector3 vPos) = 0;
};

class CSteeringController {
public:
    unsigned char m_pad00[0x10];
    CNavActor* m_pActor;
    unsigned char m_pad14[0xCC];
    CPathFollower* m_pPathFollower;
    unsigned char m_padE4[0x08];
    CPathBlendState* m_pBlendState;

    void UpdateBaseSteering(float fDeltaTime);
    void UpdateSteering(float fDeltaTime);
};

void CSteeringController::UpdateSteering(float fDeltaTime) {
    if (m_pBlendState->m_fBlendWeight == 0.0f) {
        m_pActor->SetWorldPosition(m_pPathFollower->GetTargetPosition());
    }
    UpdateBaseSteering(fDeltaTime);
}
