// Function: je_game_0045c3a0
// Address:  0x0045c3a0 (480 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:44:37.638Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045c3a0
/*
 * Notes:
 * CMovementController::TryStartTurnAnim() detects sharp direction reversals (> pi/2 radians, 1.5707964f) between the creature's desired direction m_vDesiredDir (+0x6c) and current facing m_vFacing (+0x78) via VectorAngle, and triggers the appropriate pivot animation. When the angle exceeds pi/2, it clears combat flag 0x2c on m_pCreature (+0x90) via SetCombatFlag(0x2c, 0, -1, 2.0f) and selects an animation ID based on speed against m_pCreature->m_pMovementStats->m_fWalkSpeed (+0x524 -> +0x4c): 0x138 if VectorLength(&m_vVelocity) (+0x54) > walk speed, 0x13e if VectorLength(&m_vPrevVelocity) (+0x60) >= walk speed, or 0x27/0x26 depending on whether VectorCross(desired, facing).z < 0.0f. It then queries virtual GetAnimTrack (vtable +0xcc) for all four turn animation IDs (0x27, 0x26, 0x138, 0x13e); if none is playing, it invokes m_AnimController.PlayAnim(nAnimId, 1.0f, 0, 0, 0) (+0x528). Using a single return variable bResult initialized to 0 and set to 1 before the IsPlaying checks reproduces MSVC 7.1's xor ebp, ebp / mov ebx, 1 allocation and three tail epilogues.
 */

struct Vector {
    float x;
    float y;
    float z;
};

extern "C" float VectorAngle(const Vector* pA, const Vector* pB);
extern "C" float VectorLength(const Vector* pVec);
extern "C" Vector* VectorCross(Vector* pOut, const Vector* pA, const Vector* pB);

class CAnimTrack {
public:
    int IsPlaying();
};

class CAnimController {
public:
    int PlayAnim(int nAnimId, float fSpeed, int nArg3, int nArg4, int nArg5);
};

struct CMovementStats {
    unsigned char m_pad00[0x4c];
    float m_fWalkSpeed;
};

class CNWSCreature {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50();
    virtual CAnimTrack* GetAnimTrack(int nAnimId);

    unsigned char m_pad04[0x520];
    CMovementStats* m_pMovementStats;
    CAnimController m_AnimController;

    void SetCombatFlag(int nFlag, int bEnable, int nParam, float fDuration);
};

class CMovementController {
public:
    unsigned char m_pad00[0x54];
    Vector m_vVelocity;
    Vector m_vPrevVelocity;
    Vector m_vDesiredDir;
    Vector m_vFacing;
    unsigned char m_pad84[0x0c];
    CNWSCreature* m_pCreature;

    inline Vector GetDesiredDir() const { return m_vDesiredDir; }
    inline Vector GetFacing() const { return m_vFacing; }

    int TryStartTurnAnim();
};

int CMovementController::TryStartTurnAnim() {
    int bResult = 0;
    if (VectorAngle(&GetDesiredDir(), &GetFacing()) > 1.5707964f) {
        m_pCreature->SetCombatFlag(0x2c, 0, -1, 2.0f);

        int nAnimId;
        float fSpeed1 = m_pCreature->m_pMovementStats->m_fWalkSpeed;
        if (VectorLength(&m_vVelocity) > fSpeed1) {
            nAnimId = 0x138;
        } else {
            float fSpeed2 = m_pCreature->m_pMovementStats->m_fWalkSpeed;
            if (VectorLength(&m_vPrevVelocity) >= fSpeed2) {
                nAnimId = 0x13e;
            } else {
                Vector vOut;
                if (VectorCross(&vOut, &GetDesiredDir(), &GetFacing())->z < 0.0f) {
                    nAnimId = 0x27;
                } else {
                    nAnimId = 0x26;
                }
            }
        }

        bResult = 1;
        if (!m_pCreature->GetAnimTrack(0x27)->IsPlaying() &&
            !m_pCreature->GetAnimTrack(0x26)->IsPlaying() &&
            !m_pCreature->GetAnimTrack(0x138)->IsPlaying() &&
            !m_pCreature->GetAnimTrack(0x13e)->IsPlaying()) {
            bResult = m_pCreature->m_AnimController.PlayAnim(nAnimId, 1.0f, 0, 0, 0);
        }
    }
    return bResult;
}
