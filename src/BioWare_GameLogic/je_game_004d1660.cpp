// Function: je_game_004d1660
// Address:  0x004d1660 (487 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:00:45.959Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d1660
/*
 * Notes:
 * Executes the AI MoveAwayFromLocation action node (CCreature::AIActionMoveAwayFromLocation) for a creature, computing a walkmesh-valid flee destination when the creature is within fMoveAwayRange of the target point, re-queuing the action node, and inserting a MoveToPoint sub-action.
 * 
 * Parameters & Fields:
 * - pNode (CActionNode*): action parameters at +0x34..+0x4C (vTargetPos x/y/z, bRun, fMoveAwayRange, nParam5, optional nParam6 when m_nNumParams at +0x66 >= 7) and group ID m_nGroupId (uint16 at +0x64).
 * - CCreature: +0x08 m_nObjId, +0x44 m_vPosition, virtual GetActionQueue (vtable+0x7C), virtual GetPersonalSpace (vtable+0xDC).
 * - Return codes: g_nActionFailed (0x006f15d0 = 3) when impaired by effect 9 or 8 or without a valid area; g_nActionComplete (0x006f15cc = 2) otherwise.
 * 
 * Algorithm & Side Effects:
 * - Rejects execution if HasEffect(9) or HasEffect(8) (0x004b81f0) or GetArea() (0x004d8180) returns null.
 * - Unpacks target coordinates, run flag, range, and optional 7th parameter (default -1).
 * - Computes 2D distance VectorLength2D(m_vPosition - vTargetPos) (0x005c09a0). When <= fMoveAwayRange:
 *   - Calls CArea::ComputeFleePoint (0x00411380) with m_vPosition, vTargetPos, fMoveAwayRange, GetPersonalSpace(), and m_nObjId, writing the destination back into vDiff.
 *   - If GetActionQueue() is non-null, re-inserts action 0x18 with the 7 typed parameters via CActionQueue::InsertAction (0x004da670).
 *   - If the computed flee point differs from m_vPosition (!VectorsEqual at 0x005c2930), queues AddMoveToPointAction (0x004d1090).
 *   - Calls CompleteActionGroup(m_nGroupId) (0x004d1160).
 * 
 * Compiler Codegen Notes:
 * - Caching int nObjId = m_nObjId before calling ComputeFleePoint shifts MSVC 7.1's scratch register round-robin phase (eax/ecx/edx) by one, matching all 179 instructions and exact 0x28 stack frame.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

inline Vector operator-(const Vector& a, const Vector& b) {
    return Vector(a.x - b.x, a.y - b.y, a.z - b.z);
}

extern "C" {
    float VectorLength2D(const Vector* pVec);
    int VectorsEqual(const Vector* pA, const Vector* pB);
}

extern int g_nActionComplete;
extern int g_nActionFailed;

struct CActionNode {
    unsigned char m_pad00[0x34];
    float m_fTargetX;             // +0x34
    float m_fTargetY;             // +0x38
    float m_fTargetZ;             // +0x3C
    int m_bRun;                   // +0x40
    float m_fMoveAwayRange;       // +0x44
    int m_nParam5;                // +0x48
    int m_nParam6;                // +0x4C
    unsigned char m_pad50[0x14];
    unsigned short m_nGroupId;    // +0x64
    unsigned short m_nNumParams;  // +0x66
};

struct CArea {
    void ComputeFleePoint(Vector* pOutDest, Vector vFrom, Vector vAwayFrom, float fRange, float fRadius, int nObjId);
};

struct CActionQueue {
    void InsertAction(
        int nActionId, unsigned short nGroupId,
        int nT0, void* pA0, int nT1, void* pA1, int nT2, void* pA2,
        int nT3, void* pA3, int nT4, void* pA4, int nT5, void* pA5,
        int nT6, void* pA6,
        int nZ0, int nZ1, int nZ2, int nZ3, int nZ4,
        int nZ5, int nZ6, int nZ7, int nZ8, int nZ9);
};

class CCreature {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30();
    virtual CActionQueue* GetActionQueue();           // +0x7C
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50(); virtual void VFunc51();
    virtual void VFunc52(); virtual void VFunc53(); virtual void VFunc54();
    virtual float GetPersonalSpace();                 // +0xDC

    unsigned char m_pad04[0x04];
    int m_nObjId;         // +0x08
    unsigned char m_pad0C[0x38];
    Vector m_vPosition;   // +0x44

    int HasEffect(int nEffectId);
    CArea* GetArea();
    void AddMoveToPointAction(unsigned short nGroupId, Vector vDest, int nAreaId, int bRun, int nArg4, int nArg5, int nParam6, int nArg7);
    void CompleteActionGroup(unsigned short nGroupId);

    int AIActionMoveAwayFromLocation(CActionNode* pNode);
};

int CCreature::AIActionMoveAwayFromLocation(CActionNode* pNode) {
    if (HasEffect(9)) {
        return g_nActionFailed;
    }
    if (HasEffect(8)) {
        return g_nActionFailed;
    }

    Vector vTargetPos(0.0f, 0.0f, 0.0f);
    CArea* pArea = GetArea();
    if (!pArea) {
        return g_nActionFailed;
    }

    vTargetPos.x = pNode->m_fTargetX;
    vTargetPos.y = pNode->m_fTargetY;
    vTargetPos.z = pNode->m_fTargetZ;
    int bRun = pNode->m_bRun;
    float fMoveAwayRange = pNode->m_fMoveAwayRange;
    int nParam5 = pNode->m_nParam5;
    int nParam6 = -1;
    if (pNode->m_nNumParams >= 7) {
        nParam6 = pNode->m_nParam6;
    }

    Vector vDiff = m_vPosition - vTargetPos;

    if (VectorLength2D(&vDiff) <= fMoveAwayRange) {
        int nObjId = m_nObjId;
        pArea->ComputeFleePoint(&vDiff, m_vPosition, vTargetPos, fMoveAwayRange, GetPersonalSpace(), nObjId);

        unsigned short nGroupId = pNode->m_nGroupId;
        if (GetActionQueue()) {
            GetActionQueue()->InsertAction(
                0x18, nGroupId,
                2, &vTargetPos.x, 2, &vTargetPos.y, 2, &vTargetPos.z,
                1, &bRun, 2, &fMoveAwayRange, 1, &nParam5, 1, &nParam6,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        }

        if (!VectorsEqual(&vDiff, &m_vPosition)) {
            AddMoveToPointAction(pNode->m_nGroupId, vDiff, -1, bRun, 0, 0, nParam6, -1);
        }
        CompleteActionGroup(pNode->m_nGroupId);
    }

    return g_nActionComplete;
}
