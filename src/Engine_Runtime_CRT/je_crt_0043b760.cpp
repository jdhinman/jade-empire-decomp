// Function: je_crt_0043b760
// Address:  0x0043b760 (696 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:27:31.552Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043b760
/*
 * Notes:
 * CAICombatController::UpdateMovement (0x0043b760, 696 bytes) selects and executes a tactical combat movement maneuver (advance, retreat, or strafe left/right) toward or around an AI creature's combat target.
 * 
 * Parameters & Data Layout:
 * - __thiscall on CAICombatController (0 stack args, returns int 1 if movement was initiated or 0 if no target was found):
 *   - m_pOwner (+0x04): CCreature* (holds m_vPosition at +0x44, m_vFacing at +0x50, m_nCombatState at +0x668, and vtable slot +0xdc returning float GetMoveTime()).
 *   - m_bFlagC0 (+0xc0), m_bFlagE8 (+0xe8), m_bFlagEC (+0xec): combat state/movement override flags.
 *   - m_bMoving (+0xf8): set to 1 upon initiating a move maneuver.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes fRange = 1.0f, bCloseRange = 0, bExtended = 0, bResult = 0. If m_pOwner has status effect 6 or 7 and m_nCombatState == 0, calls ResetCombatMovement() (0x437d00).
 * 2. Adjusts search range: if (m_bFlagEC || m_bFlagE8) && !m_bFlagC0, sets fRange = 2.0f and bCloseRange = 1; else if m_pOwner has effect 0x33 or 2, sets fRange = 4.0f and bExtended = 1.
 * 3. Queries FindMoveTarget(fRange) (0x438780). If non-null:
 *    - Computes fDist = Vector3Length(pTarget->m_vPosition - m_pOwner->m_vPosition) and randomizes fDuration = ((float)rand() / 32767.0f) * fDist + ((bCloseRange || bExtended) ? 1.0f : 0.5f).
 *    - Calls ChooseMoveDirection(pTarget->m_vPosition, m_pOwner->m_vFacing, 1) (0x437770) to pick maneuver index 0..7.
 *    - Re-checks cancel conditions (effects 6/7 with combatState 0, or m_bFlagEC/m_bFlagE8) calling ResetCombatMovement().
 *    - With 10% chance (rand()/32767.0f <= 0.1f) when !bCloseRange, calls MoveForward(1.0f).
 *    - Switches on nMoveDir (8-entry jump table at 0x43b9f8): cases 0/4/5 call MoveForward (0x43b190), cases 1/6/7 call MoveBackward (0x43b220), case 2 calls Strafe(..., 0), case 3 calls Strafe(..., 1) (0x43b320), each with m_pOwner->GetMoveTime() + fDuration.
 *    - If m_pOwner has effect 0x33, calls m_pOwner->FaceTarget(pTarget, 1, 0) (0x4c2720). Sets m_bMoving = 1 and bResult = 1.
 * 
 * Compiler & ABI Details:
 * - Compiled with MSVC 7.1 /O2; local frame is 0x14 bytes (fRange/fDist/fDuration at [esp+0x10], bCloseRange/rand temp at [esp+0x14], and 12-byte inline operator- GameVec3 temp at [esp+0x18..0x23]).
 * - Declaring bResult = 0 after bExtended = 0 assigns ebx=0 across prologue checks and tail return, spilling bCloseRange to [esp+0x14].
 */

#include "je_common.h"

extern "C" int rand();

struct GameVec3 {
    float x, y, z;

    inline GameVec3() {}
    inline GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline GameVec3 operator-(const GameVec3& a, const GameVec3& b) {
    return GameVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

extern "C" float Vector3Length(const GameVec3& v);

class CCreature {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0c() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1c() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2c() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3c() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4c() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5c() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6c() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7c() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8c() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9c() = 0;
    virtual void VFunca0() = 0;
    virtual void VFunca4() = 0;
    virtual void VFunca8() = 0;
    virtual void VFuncac() = 0;
    virtual void VFuncb0() = 0;
    virtual void VFuncb4() = 0;
    virtual void VFuncb8() = 0;
    virtual void VFuncbc() = 0;
    virtual void VFuncc0() = 0;
    virtual void VFuncc4() = 0;
    virtual void VFuncc8() = 0;
    virtual void VFunccc() = 0;
    virtual void VFuncd0() = 0;
    virtual void VFuncd4() = 0;
    virtual void VFuncd8() = 0;
    virtual float GetMoveTime() = 0;

    uint8_t m_pad04[0x40];
    GameVec3 m_vPosition;
    GameVec3 m_vFacing;
    uint8_t m_pad5c[0x60c];
    int m_nCombatState;

    int HasEffect(int nEffectId);
    void FaceTarget(CCreature* pTarget, int nParam1, int nParam2);
};

class CAICombatController {
public:
    uint8_t m_pad00[0x4];
    CCreature* m_pOwner;
    uint8_t m_pad08[0xb8];
    int m_bFlagC0;
    uint8_t m_padc4[0x24];
    int m_bFlagE8;
    int m_bFlagEC;
    uint8_t m_padf0[0x8];
    int m_bMoving;

    void ResetCombatMovement();
    CCreature* FindMoveTarget(float fRange);
    int ChooseMoveDirection(GameVec3 vTargetPos, GameVec3 vOwnerFacing, int bFlag);
    void MoveForward(float fDuration);
    void MoveBackward(float fDuration);
    void Strafe(float fDuration, int bRight);

    int UpdateMovement();
};

int CAICombatController::UpdateMovement() {
    float fRange = 1.0f;
    int bCloseRange = 0;
    int bExtended = 0;
    int bResult = 0;

    if (m_pOwner && (m_pOwner->HasEffect(6) == 1 || m_pOwner->HasEffect(7) == 1) && m_pOwner->m_nCombatState == 0) {
        ResetCombatMovement();
    }

    if ((m_bFlagEC || m_bFlagE8) && !m_bFlagC0) {
        fRange = 2.0f;
        bCloseRange = 1;
    } else if (m_pOwner->HasEffect(0x33) || m_pOwner->HasEffect(2)) {
        fRange = 4.0f;
        bExtended = 1;
    }

    CCreature* pTarget = FindMoveTarget(fRange);
    if (pTarget) {

    float fDist = Vector3Length(pTarget->m_vPosition - m_pOwner->m_vPosition);

    float fDuration;
    if (!bCloseRange && !bExtended) {
        fDuration = ((float)rand() / 32767.0f) * fDist + 0.5f;
    } else {
        fDuration = ((float)rand() / 32767.0f) * fDist + 1.0f;
    }

    int nMoveDir = ChooseMoveDirection(pTarget->m_vPosition, m_pOwner->m_vFacing, 1);

    if (m_pOwner && (m_pOwner->HasEffect(6) == 1 || m_pOwner->HasEffect(7) == 1) && m_pOwner->m_nCombatState == 0) {
        ResetCombatMovement();
    }

    if (m_bFlagEC || m_bFlagE8) {
        ResetCombatMovement();
    }

    if (((float)rand() / 32767.0f) <= 0.1f && !bCloseRange) {
        MoveForward(1.0f);
    }

    switch (nMoveDir) {
    case 0:
    case 4:
    case 5:
        MoveForward(m_pOwner->GetMoveTime() + fDuration);
        break;
    case 1:
    case 6:
    case 7:
        MoveBackward(m_pOwner->GetMoveTime() + fDuration);
        break;
    case 2:
        Strafe(m_pOwner->GetMoveTime() + fDuration, 0);
        break;
    case 3:
        Strafe(m_pOwner->GetMoveTime() + fDuration, 1);
        break;
    }

    if (m_pOwner->HasEffect(0x33)) {
        m_pOwner->FaceTarget(pTarget, 1, 0);
    }

        m_bMoving = 1;
        bResult = 1;
    }
    return bResult;
}
