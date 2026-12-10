// Function: je_game_004c94a0
// Address:  0x004c94a0 (2623 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:51:44.935Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c94a0
/*
 * Notes:
 * CCreature::FollowPath (BioWare_GameLogic.cpp, 2,623 bytes) advances an actor along its active A* pathfinder waypoint list or directly toward its final destination vector, returning a path status code (g_nPathInProgress = 1, g_nPathComplete = 2, or g_nPathBlocked = 3).
 * 
 * Key Structs & Offsets:
 * - CCreature inherits CGameObject (+0x04 m_nFlags, +0x44 m_vPosition) and stores +0x400 m_pathData, +0x408 m_pPath (CPathList* whose +0x00 m_pHead points to CPathNode with +0x0c m_nCellId), +0x414 m_vDestination, +0x43c m_bNoRotate, +0x440 m_fOverrideSpeed, +0x444 m_fArriveDistSq, +0x458 m_fCurrentSpeed, +0x524 m_pMoveStats (CMoveStats: +0x40 walk, +0x44 default, +0x48 run, +0x4c sprint), +0x52c m_nAnimState, +0x570 m_fSpeedMult, +0x678 m_statusEffects, and +0x7ac m_bForceCollision.
 * - CServerApp (+0x20 m_fDeltaTime, +0xa0 m_pModule) -> CModule (+0x1e0 m_pPathfinder -> +0x00 m_pPool, +0x04 m_pGrid with +0x14 m_pFlags and +0x1c m_fCellSize; +0x1ec m_nCombatFlag).
 * 
 * Algorithm & Side Effects:
 * 1. Speed & Step Distance: Uses m_fOverrideSpeed if nonzero; otherwise switches on CAnimRules::GetMoveMode(m_nAnimState, 0) (cases 5/20 sprint, 4/19 run, 2/17 walk, default) and multiplies by GetSpeedScale(m_nAnimState, 0), storing m_fCurrentSpeed. Clamps frame delta >= 0.1s to 1/30s (0.033333335f) and computes fStepDist = fDt * m_fSpeedMult * fSpeed.
 * 2. Waypoint vs Final Destination: Samples the PC's current path-grid cell flag. If m_pPath->m_pHead exists, queries CArea::GetGroundHeight at the waypoint cell center (falling back to m_vPosition.z or PC z when -9.0f), normalizes the 3D direction, projects vNextPos, and checks grid collision flags (0xff/0xfe) with one cell-width lookahead when not in combat or m_bForceCollision is set. Clears AI target ID (0xffffffff), turns at 15.0 rad/s via TurnTowards (calling CAnimNode::UpdateTurn if still turning), clamps overshoot via IsPointInCell, and calls MoveToPosition. Popping a reached node frees it to CPathNodePool, logs a warning if an NPC pivot falls within a stationary PC's personal-space radius, and refreshes CArea::UpdatePathSegment unless flag 0x40 is set.
 * 3. Direct Final Leg: When m_pPath->m_pHead is null, moves toward m_vDestination while squared distance exceeds m_fArriveDistSq (clamping step to VectorLength(&vDelta)); on arrival, calls StopMovement(0) unless status effect 7 is active. Any non-in-progress result calls ResetSearch() and ClearPath(&m_pathData).
 * 
 * Modding Hooks & Codegen Notes:
 * - Adjusting m_fOverrideSpeed, m_fSpeedMult, or the 0.1s delta clamp alters all NPC/PC path-following pacing; toggling m_bForceCollision overrides combat grid-blocking bypasses.
 * - Exact MSVC 7.1 codegen requires inline CAnimRules::GetMoveMode/GetSpeedScale wrappers, shared top-level CVector vDir (for stack-slot frequency coloring), x*x+y*y+z*z dot-product order, and inline CGameObject::GetPosition check.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
    void LogWarning(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    int m_pad00[2];
    CExoDebug* m_pDebug; // +0x08

    CExoDebug* GetDebug() { return m_pDebug; }
};

extern CExoBase* g_pExoBase;

struct CObjectId {
    unsigned long m_nId;

    CObjectId() {}
    CObjectId(unsigned long n) : m_nId(n) {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
    operator unsigned long() const { return m_nId; }
};

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector operator*(float s) const {
        return CVector(x * s, y * s, z * s);
    }
    CVector operator+(const CVector& o) const {
        return CVector(x + o.x, y + o.y, z + o.z);
    }
    CVector SubInline(const CVector& o) const {
        return CVector(x - o.x, y - o.y, z - o.z);
    }
};

CVector operator-(const CVector& a, const CVector& b);
extern "C" CVector NormalizeVector(const CVector& v);
extern "C" float VectorLength(const CVector* pVec);

class CAnimTable {
public:
    int GetMoveMode(int nAnimState, int nFlag);
    float GetSpeedScale(int nAnimState, int nFlag);
};

class CAnimRules {
public:
    int m_pad00[6];
    CAnimTable m_animTable; // +0x18

    int GetMoveMode(int nAnimState, int nFlag) { return m_animTable.GetMoveMode(nAnimState, nFlag); }
    float GetSpeedScale(int nAnimState, int nFlag) { return m_animTable.GetSpeedScale(nAnimState, nFlag); }
};

extern CAnimRules* g_pAnimRules;

class CMoveStats {
public:
    int m_pad00[16];
    float m_fWalkSpeed;    // +0x40
    float m_fDefaultSpeed; // +0x44
    float m_fRunSpeed;     // +0x48
    float m_fSprintSpeed;  // +0x4c
};

struct CPosData {
    int m_pad00;
    CVector m_vPos; // +0x04
};

class CAnimNode {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void UpdateTurn(); // +0x54 (slot 21)
};

class CVisualObject {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual CAnimNode* GetAnimNode(int nFlags); // +0x0c (slot 3)
};

class CCreatureAI {
public:
    int m_pad00[21];
    CObjectId m_oidTarget; // +0x54

    CObjectId GetTargetId() { return m_oidTarget; }
    void SetTargetId(unsigned long oid);
    int GetCurrentAction();
};

class CStatusEffectList {
public:
    int HasEffect(int nEffectId);
};

class CGameObject {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void* AsPC(); // +0x28 (slot 10)
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual CPosData* GetPosData(); // +0x74 (slot 29)
    virtual void VFunc30() {}
    virtual CCreatureAI* GetAI();   // +0x7c (slot 31)
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void VFunc42() {}
    virtual void VFunc43() {}
    virtual void VFunc44() {}
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual void VFunc48() {}
    virtual void VFunc49() {}
    virtual void VFunc50() {}
    virtual CVisualObject* GetVisualObject(); // +0xcc (slot 51)
    virtual void VFunc52() {}
    virtual void VFunc53() {}
    virtual void VFunc54() {}
    virtual float GetRadius(); // +0xdc (slot 55)

    unsigned int m_nFlags; // +0x04
    int m_pad08[15];
    CVector m_vPosition;   // +0x44..+0x4f

    CVector& GetPositionInline() {
        if (!GetPosData()) {
            g_pExoBase->m_pDebug->Assert(0xe3, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
                "CGameObject::GetPosition() Object does not have positional data");
        }
        return GetPosData()->m_vPos;
    }
    CVector& GetPosition();
};

class CPathNode {
public:
    int m_pad00[3];
    int m_nCellId; // +0x0c
};

class CPathList {
public:
    CPathNode* m_pHead; // +0x00

    int PopHead();
};

class CPathNodePool {
public:
    void FreeNode(int nNode);
};

class CPathGrid {
public:
    int m_pad00[5];
    unsigned char* m_pFlags; // +0x14
    int m_pad18;
    float m_fCellSize;       // +0x1c

    int GetCellIndex(float x, float y, int bFlag);
    CVector GetNodePosition(int nCellId);
    int IsPointInCell(int nCellId, float x, float y);
};

class CPathfinder {
public:
    CPathNodePool* m_pPool; // +0x00
    CPathGrid* m_pGrid;     // +0x04

    CPathNodePool* GetPool() { return m_pPool; }
    CPathGrid* GetGrid() { return m_pGrid; }

    void ResetSearch();
    void ClearPath(void* pPathData);
};

class CCreature;

class CArea {
public:
    float GetGroundHeight(CVector vPos, int a, int b);
    void UpdatePathSegment(CCreature* pCreature, CVector* pFrom, CVector* pTo, float fRadius);
};

class CModule {
public:
    int m_pad00[120];
    CPathfinder* m_pPathfinder; // +0x1e0
    int m_pad1e4[2];
    unsigned int m_nCombatFlag; // +0x1ec

    CPathfinder* GetPathfinder() { return m_pPathfinder; }
    CGameObject* GetPC();
    CArea* GetCurrentArea();
};

class CServerApp {
public:
    int m_pad00[8];
    float m_fDeltaTime; // +0x20
    int m_pad24[31];
    CModule* m_pModule; // +0xa0

    CModule* GetModule() { return m_pModule; }
};

extern CServerApp* g_pServer;

extern int g_nPathInProgress;
extern int g_nPathComplete;
extern int g_nPathBlocked;

class CCreature : public CGameObject {
public:
    int m_pad50[236];                   // +0x50..+0x3ff
    int m_pathData;                     // +0x400
    int m_pad404;                       // +0x404
    CPathList* m_pPath;                 // +0x408
    int m_pad40c[2];                    // +0x40c..+0x413
    CVector m_vDestination;             // +0x414..+0x41f
    int m_pad420[7];                    // +0x420..+0x43b
    int m_bNoRotate;                    // +0x43c
    float m_fOverrideSpeed;             // +0x440
    float m_fArriveDistSq;              // +0x444
    int m_pad448[4];                    // +0x448..+0x457
    float m_fCurrentSpeed;              // +0x458
    int m_pad45c[50];                   // +0x45c..+0x523
    CMoveStats* m_pMoveStats;           // +0x524
    int m_pad528;                       // +0x528
    int m_nAnimState;                   // +0x52c
    int m_pad530[16];                   // +0x530..+0x56f
    float m_fSpeedMult;                 // +0x570
    int m_pad574[65];                   // +0x574..+0x677
    CStatusEffectList m_statusEffects;  // +0x678
    int m_pad67c[76];                   // +0x67c..+0x7ab
    int m_bForceCollision;              // +0x7ac

    int CheckStepValid(CVector* pPos, int a, int b);
    void StopMovement(int bFlag);
    int TurnTowards(CVector vDir, int a, int b, float fRate);
    int MoveToPosition(CVector* pPos, int bFlag);

    int FollowPath();
};

int CCreature::FollowPath() {
    CVector vNextPos(0.0f, 0.0f, 0.0f);
    CVector vDelta(0.0f, 0.0f, 0.0f);
    CVector vStartPos(0.0f, 0.0f, 0.0f);
    CVector vDir;
    CPathGrid* pGrid = g_pServer->GetModule()->GetPathfinder()->GetGrid();

    float fSpeed = 0.0f;
    if (m_fOverrideSpeed != 0.0f) {
        fSpeed = m_fOverrideSpeed;
    } else {
        CMoveStats* pStats = m_pMoveStats;
        if (pStats) {
            switch (g_pAnimRules->GetMoveMode(m_nAnimState, 0)) {
            case 5:
            case 20:
                fSpeed = pStats->m_fSprintSpeed;
                break;
            case 4:
            case 19:
                fSpeed = pStats->m_fRunSpeed;
                break;
            case 2:
            case 17:
                fSpeed = pStats->m_fWalkSpeed;
                break;
            default:
                fSpeed = pStats->m_fDefaultSpeed;
                break;
            }
        }
        fSpeed = g_pAnimRules->GetSpeedScale(m_nAnimState, 0) * fSpeed;
    }

    m_fCurrentSpeed = fSpeed;
    float fDt = g_pServer->m_fDeltaTime;
    if (fDt >= 0.1f) {
        fDt = 0.033333335f;
    }
    float fStepDist = fDt * m_fSpeedMult * fSpeed;

    vStartPos = g_pServer->GetModule()->GetPC()->GetPositionInline();
    int nStartIdx = g_pServer->GetModule()->GetPathfinder()->GetGrid()->GetCellIndex(vStartPos.x, vStartPos.y, 1);
    unsigned char nStartFlag = g_pServer->GetModule()->GetPathfinder()->GetGrid()->m_pFlags[nStartIdx];

    int nResult;
    CPathNode* pNode = m_pPath->m_pHead;
    if (pNode) {
        CVector vWaypoint;
        float fHeight = g_pServer->GetModule()->GetCurrentArea()->GetGroundHeight(
            vWaypoint = g_pServer->GetModule()->GetPathfinder()->GetGrid()->GetNodePosition(pNode->m_nCellId),
            0, 0);
        if (fHeight == -9.0f) {
            if (m_vPosition.z != -9.0f) {
                fHeight = m_vPosition.z;
            } else {
                fHeight = g_pServer->GetModule()->GetPC()->GetPosition().z;
            }
        }

        vDir = NormalizeVector(CVector(vWaypoint.x - m_vPosition.x, vWaypoint.y - m_vPosition.y, fHeight - m_vPosition.z));
        CVector vStep = vDir * fStepDist;
        vDir.z = 0.0f;
        vNextPos = vStep + m_vPosition;

        int nNextIdx = g_pServer->GetModule()->GetPathfinder()->GetGrid()->GetCellIndex(vNextPos.x, vNextPos.y, 1);
        CPathGrid* pGrid2 = g_pServer->GetModule()->GetPathfinder()->GetGrid();
        unsigned char nNextFlag = pGrid2->m_pFlags[nNextIdx];
        if ((g_pServer->GetModule()->m_nCombatFlag <= 0 || m_bForceCollision) &&
            (nNextFlag == 0xff || nNextFlag == 0xfe)) {
            vStartPos = (vDir * pGrid2->m_fCellSize) + vNextPos;
            int nSlideIdx = g_pServer->GetModule()->GetPathfinder()->GetGrid()->GetCellIndex(vStartPos.x, vStartPos.y, 1);
            nNextFlag = g_pServer->GetModule()->GetPathfinder()->GetGrid()->m_pFlags[nSlideIdx];
        }

        if ((g_pServer->GetModule()->m_nCombatFlag <= 0 || m_bForceCollision) &&
            nStartFlag != 0xff && nStartFlag != 0xfe &&
            (nNextFlag == 0xff || nNextFlag == 0xfe || !CheckStepValid(&vNextPos, 1, -1))) {
            StopMovement(0);
            nResult = g_nPathBlocked;
        } else {
            int bTurnOk = 1;
            if (!m_bNoRotate) {
                if (GetAI()->GetTargetId() != 0xffffffff) {
                    GetAI()->SetTargetId(0xffffffff);
                }
                bTurnOk = TurnTowards(vDir, 0, 0, 15.0f);
            }
            if (bTurnOk) {
                int bCurInCell = pGrid->IsPointInCell(pNode->m_nCellId, m_vPosition.x, m_vPosition.y);
                int bNextInCell = pGrid->IsPointInCell(pNode->m_nCellId, vNextPos.x, vNextPos.y);
                if (bCurInCell && !bNextInCell) {
                    vNextPos = pGrid->GetNodePosition(pNode->m_nCellId);
                }

                if (MoveToPosition(&vNextPos, 1)) {
                    if (bCurInCell) {
                        int nPopped = m_pPath->PopHead();
                        g_pServer->GetModule()->GetPathfinder()->GetPool()->FreeNode(nPopped);
                        CPathNode* pNext = m_pPath->m_pHead;
                        if (pNext) {
                            vStartPos = g_pServer->GetModule()->GetPathfinder()->GetGrid()->GetNodePosition(pNext->m_nCellId);
                            if (!AsPC()) {
                                CGameObject* pPC = g_pServer->GetModule()->GetPC();
                                int nPCAction = pPC->GetAI()->GetCurrentAction();
                                if (nPCAction != 5 && nPCAction != 0x1a) {
                                    CVector vDiff = vStartPos - pPC->GetPosition();
                                    float fDistSq = vDiff.x * vDiff.x + vDiff.y * vDiff.y + vDiff.z * vDiff.z;
                                    float fRadius = pPC->GetRadius();
                                    if (pPC->GetRadius() * fRadius >= fDistSq) {
                                        g_pExoBase->m_pDebug->LogWarning(0x195b, ".\\ccreature.cpp",
                                            "Pivot point on NPC path is within stationary PC's personal space");
                                    }
                                }
                            }
                            if (!(m_nFlags & 0x40)) {
                                g_pServer->GetModule()->GetCurrentArea()->UpdatePathSegment(this, &vNextPos, &vStartPos, GetRadius());
                            }
                        }
                    }
                    return g_nPathInProgress;
                } else {
                    StopMovement(0);
                    nResult = g_nPathBlocked;
                }
            } else {
                GetVisualObject()->GetAnimNode(0xff)->UpdateTurn();
                return g_nPathInProgress;
            }
        }
    } else {
        CVector vDest = m_vDestination;
        vDelta = vDest.SubInline(m_vPosition);

        if (vDelta.x * vDelta.x + vDelta.y * vDelta.y + vDelta.z * vDelta.z > m_fArriveDistSq) {
            vDir = NormalizeVector(vDelta);
            CVector vStep = vDir * ((VectorLength(&vDelta) > fStepDist) ? fStepDist : VectorLength(&vDelta));
            vDir.z = 0.0f;
            vNextPos = vStep + m_vPosition;

            int nNextIdx = g_pServer->GetModule()->GetPathfinder()->GetGrid()->GetCellIndex(vNextPos.x, vNextPos.y, 1);
            CPathGrid* pGrid2 = g_pServer->GetModule()->GetPathfinder()->GetGrid();
            unsigned char nNextFlag = pGrid2->m_pFlags[nNextIdx];
            if ((g_pServer->GetModule()->m_nCombatFlag <= 0 || m_bForceCollision) &&
                (nNextFlag == 0xff || nNextFlag == 0xfe)) {
                vStartPos = (vDir * pGrid2->m_fCellSize) + vNextPos;
                int nSlideIdx = g_pServer->GetModule()->GetPathfinder()->GetGrid()->GetCellIndex(vStartPos.x, vStartPos.y, 1);
                nNextFlag = g_pServer->GetModule()->GetPathfinder()->GetGrid()->m_pFlags[nSlideIdx];
            }

            if ((g_pServer->GetModule()->m_nCombatFlag <= 0 || m_bForceCollision) &&
                nStartFlag != 0xff && nStartFlag != 0xfe &&
                (nNextFlag == 0xff || nNextFlag == 0xfe || !CheckStepValid(&vNextPos, 1, -1))) {
                StopMovement(0);
                nResult = g_nPathBlocked;
            } else {
                int bTurnOk = 1;
                if (!m_bNoRotate) {
                    if (GetAI()->GetTargetId() != 0xffffffff) {
                        GetAI()->SetTargetId(0xffffffff);
                    }
                    bTurnOk = TurnTowards(vDir, 0, 0, 15.0f);
                }
                nResult = g_nPathInProgress;
                if (bTurnOk) {
                    if (!MoveToPosition(&vNextPos, 1)) {
                        nResult = g_nPathComplete;
                    }
                } else {
                    GetVisualObject()->GetAnimNode(0xff)->UpdateTurn();
                }
            }
        } else {
            if (!m_statusEffects.HasEffect(7)) {
                StopMovement(0);
            }
            nResult = g_nPathComplete;
        }
    }

    if (nResult != g_nPathInProgress) {
        g_pServer->GetModule()->GetPathfinder()->ResetSearch();
        g_pServer->GetModule()->GetPathfinder()->ClearPath(&m_pathData);
    }

    return nResult;
}
