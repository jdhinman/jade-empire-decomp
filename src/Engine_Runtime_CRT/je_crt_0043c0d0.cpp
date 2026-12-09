// Function: je_crt_0043c0d0
// Address:  0x0043c0d0 (1182 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:22:49.646Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043c0d0
/*
 * Notes:
 * Role & Subsystem:
 * CCombatPlan::EvaluatePlanPosition (Engine_Runtime_CRT.cpp) evaluates an AI creature's active combat plan entry (type 5, ranged/attack positioning) to decide whether the creature needs to advance into attack range, retreat out of minimum range, close distance around line-of-sight obstructions, or strafe laterally to clear space from nearby allied creatures.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CCombatPlan* in ECX): combat plan queue with m_nCount (+0x00), m_nAlloc (+0x04), m_pEntries (+0x08, stride 0x18: +0x00 m_nMoveIndex, +0x04 m_nType), m_nState0C (+0x0c), and m_nRetreatFlag (+0x10).
 * - pCreature (CCreature*, stack +0x04): acting creature with m_oidSelf (+0x08), m_vPos (+0x44), m_vFacing (+0x50), m_pModel (+0x524), m_faction (+0x58c), m_pCombatAI (+0x620), vtable+0xdc GetRadius(), and vtable+0x11c GetCombatStyle().
 * - CCombatAI fields: m_pTarget (+0x0c), m_nField10 (+0x10), m_fTargetDist (+0x14), m_bStrafing (+0xf8), m_bBlockedLOS (+0x150).
 * - CAppManager: m_pWorld (+0xa0) -> GetPathfinder()->Raycast(), m_pRules (+0xac) -> m_pCombatRules (+0x0c) -> m_styleTable (+0x4c).
 * 
 * Algorithm & Side Effects:
 * 1. Early-outs (returns 0) if the plan queue is empty, top entry m_nType != 5 (checked via bounds-asserted CExoArrayList lookup referencing exobase.h line 0x72b), AI is busy (IsBusy(1)), or m_nRetreatFlag == 1 && m_nState0C == 0.
 * 2. Resolves the top entry's move index through the active combat style definition (adding base table count when m_bUsesBaseOffset != 0). If out of range (< 0 or >= 0xffff), clears m_nCount = 0, issues MoveCloser(1.0f), and returns 0.
 * 3. Queries fMaxRange and fMinRange for (nMoveId, nStyleId) and compares against pAI->m_fTargetDist:
 *    - If fTargetDist > fMaxRange: with 50% chance adds up to 4.0f random overshoot (rand() / 32767.0f * 4.0f), calls MoveCloser((fTargetDist - fMaxRange) + fExtra), and returns 1.
 *    - If fMinRange - 0.5f > fTargetDist: calls MoveAway(fMinRange - fTargetDist), sets m_nRetreatFlag = 1 and m_nState0C = 0, and returns 1.
 * 4. For long-range moves (fMaxRange > 10.0f) when both self and target have model components, performs a height-offset line-of-sight raycast (0x6c-byte CRaycastResult with m_nMask60 = 2, m_nFlags58 = 0) passing pCreature->m_oidSelf by value. If blocked by an object other than m_pTarget, calls MoveCloser(fTargetDist - fMinRange) and sets m_bBlockedLOS = 1.
 * 5. If LOS is clear and not already strafing, checks FindNearbyAlly(1.5f) with faction relation 3 or 4. With 50% chance when m_nField10 == 0, pops the top plan entry and returns 0; otherwise computes a randomized strafe distance (0.5f + rand/32767 * dist), calls ChooseStrafeSide, executes Strafe(radius + fStrafeDist, 0 or 1) for sides 2 or 3, sets m_bStrafing = 1, and returns 0.
 * 
 * Compiler & Codegen Details (MSVC 7.1 /O2):
 * Local frame is 0x98 bytes with no /GS cookie (CRaycastResult uses 27 scalar fields totaling 0x6c bytes). Reading m_nCount via inline GetCount() before computing nCount - 1 causes MSVC to lower via lea -> add eax, 0xffffffff on coalescing, and inline CAppManager::GetWorld() places the world pointer load immediately after the CObjectId copy-constructor branch before pushing the remaining Raycast arguments.
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

extern "C" GameVec3 __cdecl VectorSub(const GameVec3& a, const GameVec3& b);
extern "C" float __cdecl VectorLength(const GameVec3& v);
extern "C" int __cdecl rand();

struct CAssertHandler {
    void ReportAssert(int nLine, const char* sFile, int nFlag);
};

struct CErrorSystem {
    uint8_t m_pad00[0x08];
    CAssertHandler* m_pAssert; // +0x08
};

extern CErrorSystem* g_pErrorSystem;

struct CObjectId {
    uint32_t m_nId;

    CObjectId() {}
    CObjectId(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }
};

struct CRaycastResult {
    int m_f00; int m_f04; int m_f08; int m_f0c;
    int m_f10; int m_f14; int m_f18; int m_f1c;
    int m_f20; int m_f24; int m_f28; int m_f2c;
    int m_f30; int m_f34; int m_f38; int m_f3c;
    int m_f40; int m_f44; int m_f48; int m_f4c;
    uint32_t m_oidHit; // +0x50
    int m_f54;
    int m_nFlags58;    // +0x58
    float m_fDist5C;   // +0x5c
    int m_nMask60;     // +0x60
    int m_f64;
    int m_f68;

    CRaycastResult();
}; // size 0x6c

struct CModelComponent {
    float GetHeight();
};

struct CCreature;

struct CFactionComponent {
    int GetRelation(CCreature* pOther, int nFlag);
};

struct CCombatAI {
    uint8_t m_pad00[0x0c];
    CCreature* m_pTarget; // +0x0c
    int m_nField10;       // +0x10
    float m_fTargetDist;  // +0x14
    uint8_t m_pad18[0xe0];
    int m_bStrafing;      // +0xf8
    uint8_t m_padFC[0x54];
    int m_bBlockedLOS;    // +0x150

    int IsBusy(int nFlag);
    float GetStyleMaxRange(int nMoveId, int nStyleId);
    float GetStyleMinRange(int nMoveId, int nStyleId);
    int RollChance(float fChance);
    void MoveCloser(float fDist);
    void MoveAway(float fDist);
    CCreature* FindNearbyAlly(float fRadius);
    int ChooseStrafeSide(GameVec3 vOtherPos, GameVec3 vFacing, int nFlag);
    void Strafe(float fDist, int nDir);
};

struct CCreature {
    virtual ~CCreature();
    virtual void Stub01();
    virtual void Stub02();
    virtual void Stub03();
    virtual void Stub04();
    virtual void Stub05();
    virtual void Stub06();
    virtual void Stub07();
    virtual void Stub08();
    virtual void Stub09();
    virtual void Stub0A();
    virtual void Stub0B();
    virtual void Stub0C();
    virtual void Stub0D();
    virtual void Stub0E();
    virtual void Stub0F();
    virtual void Stub10();
    virtual void Stub11();
    virtual void Stub12();
    virtual void Stub13();
    virtual void Stub14();
    virtual void Stub15();
    virtual void Stub16();
    virtual void Stub17();
    virtual void Stub18();
    virtual void Stub19();
    virtual void Stub1A();
    virtual void Stub1B();
    virtual void Stub1C();
    virtual void Stub1D();
    virtual void Stub1E();
    virtual void Stub1F();
    virtual void Stub20();
    virtual void Stub21();
    virtual void Stub22();
    virtual void Stub23();
    virtual void Stub24();
    virtual void Stub25();
    virtual void Stub26();
    virtual void Stub27();
    virtual void Stub28();
    virtual void Stub29();
    virtual void Stub2A();
    virtual void Stub2B();
    virtual void Stub2C();
    virtual void Stub2D();
    virtual void Stub2E();
    virtual void Stub2F();
    virtual void Stub30();
    virtual void Stub31();
    virtual void Stub32();
    virtual void Stub33();
    virtual void Stub34();
    virtual void Stub35();
    virtual void Stub36();
    virtual float GetRadius(); // +0xdc
    virtual void Stub38();
    virtual void Stub39();
    virtual void Stub3A();
    virtual void Stub3B();
    virtual void Stub3C();
    virtual void Stub3D();
    virtual void Stub3E();
    virtual void Stub3F();
    virtual void Stub40();
    virtual void Stub41();
    virtual void Stub42();
    virtual void Stub43();
    virtual void Stub44();
    virtual void Stub45();
    virtual void Stub46();
    virtual int GetCombatStyle(); // +0x11c

    uint8_t m_pad04[0x04];
    CObjectId m_oidSelf; // +0x08
    uint8_t m_pad0C[0x38];
    GameVec3 m_vPos;     // +0x44
    GameVec3 m_vFacing;  // +0x50
    uint8_t m_pad5C[0x4c8];
    CModelComponent* m_pModel; // +0x524
    uint8_t m_pad528[0x64];
    CFactionComponent m_faction; // +0x58c
    uint8_t m_pad58D[0x93];
    CCombatAI* m_pCombatAI; // +0x620
};

struct CStyleMove {
    uint8_t m_pad00[0x14];
    int m_nMoveId; // +0x14
};

struct CStyleDef {
    uint8_t m_pad00[0x04];
    int m_nNumMoves; // +0x04
    uint8_t m_pad08[0x14];
    int m_bUsesBaseOffset; // +0x1c

    CStyleMove* GetMove(int nIndex);
};

struct CBaseMoveTable {
    uint8_t m_pad00[0x04];
    int m_nCount; // +0x04
};

struct CStyleTable {
    uint8_t m_pad00[0x08];
    CBaseMoveTable* m_pBaseTable; // +0x08

    CStyleDef* GetStyle(int nStyleId);
};

struct CCombatRules {
    uint8_t m_pad00[0x4c];
    CStyleTable m_styleTable; // +0x4c
};

struct CRulesManager {
    uint8_t m_pad00[0x0c];
    CCombatRules* m_pCombatRules; // +0x0c
};

struct CPathfinder {
    int Raycast(GameVec3* pStart, GameVec3* pEnd, float* pRadius, float fHeight, CRaycastResult* pResult, CObjectId oidIgnore, int nFlags);
};

struct CGameWorld {
    CPathfinder* GetPathfinder();
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CGameWorld* m_pWorld;   // +0xa0
    uint8_t m_padA4[0x08];
    CRulesManager* m_pRules; // +0xac

    CGameWorld* GetWorld() { return m_pWorld; }
};

extern CAppManager* g_pAppManager;

struct CPlanEntry {
    int m_nMoveIndex; // +0x00
    int m_nType;      // +0x04
    int m_nField08;
    int m_nField0C;
    int m_nField10;
    int m_nField14;
}; // size 0x18

class CCombatPlan {
public:
    int m_nCount;            // +0x00
    int m_nAlloc;            // +0x04
    CPlanEntry* m_pEntries;  // +0x08
    int m_nState0C;          // +0x0c
    int m_nRetreatFlag;      // +0x10

    CPlanEntry& GetEntry(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pErrorSystem->m_pAssert->ReportAssert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pEntries[nIndex];
    }

    int GetCount() const { return m_nCount; }
    CPlanEntry& GetEntryExternal(int nIndex);
    void PopPlan(int nIndex);

    int EvaluatePlanPosition(CCreature* pCreature);
};

int CCombatPlan::EvaluatePlanPosition(CCreature* pCreature) {
    CCombatAI* pAI = pCreature->m_pCombatAI;

    if (m_nCount == 0) {
        return 0;
    }

    if (GetEntry(m_nCount - 1).m_nType != 5) {
        return 0;
    }

    if (pAI->IsBusy(1)) {
        return 0;
    }

    if (m_nRetreatFlag == 1 && m_nState0C == 0) {
        return 0;
    }

    CRulesManager* pRules = g_pAppManager->m_pRules;
    CStyleTable* pStyleTable = &pRules->m_pCombatRules->m_styleTable;
    int nStyleId = pCreature->GetCombatStyle();
    int nCount = GetCount();
    int nLast = nCount - 1;
    int nMoveIdx = GetEntryExternal(nLast).m_nMoveIndex;
    pAI->m_bBlockedLOS = 0;

    int nMoveId = -1;
    if (nMoveIdx >= 0) {
        CStyleDef* pStyle = pStyleTable->GetStyle(nStyleId);
        if (nMoveIdx < pStyle->m_nNumMoves) {
            nMoveId = pStyleTable->GetStyle(nStyleId)->GetMove(nMoveIdx)->m_nMoveId;
            if (pStyleTable->GetStyle(nStyleId)->m_bUsesBaseOffset != 0) {
                CBaseMoveTable* pBase = pStyleTable->m_pBaseTable;
                nMoveId += pBase->m_nCount;
            }
        }
    }

    if (nMoveId < 0 || nMoveId >= 0xffff) {
        m_nCount = 0;
        pAI->MoveCloser(1.0f);
        return 0;
    }

    float fMaxRange = pAI->GetStyleMaxRange(nMoveId, nStyleId);
    float fMinRange = pAI->GetStyleMinRange(nMoveId, nStyleId);
    float fTargetDist = pAI->m_fTargetDist;

    if (fTargetDist > fMaxRange) {
        float fExtra = 0.0f;
        if (pAI->RollChance(0.5f)) {
            float fRand = (float)rand() * 3.051851e-05f;
            if (fRand > 0.0f) {
                fExtra = fRand * 4.0f;
            }
        }
        pAI->MoveCloser((fTargetDist - fMaxRange) + fExtra);
        return 1;
    }

    if (fMinRange - 0.5f > fTargetDist) {
        pAI->MoveAway(fMinRange - fTargetDist);
        m_nRetreatFlag = 1;
        m_nState0C = 0;
        return 1;
    }

    if (fMaxRange > 10.0f &&
        pCreature->m_pModel != NULL &&
        pAI->m_pTarget != NULL &&
        pAI->m_pTarget->m_pModel != NULL)
    {
        float fSelfHeight = pCreature->m_pModel->GetHeight();
        GameVec3 vStart = pCreature->m_vPos;
        vStart.z += fSelfHeight;

        GameVec3 vEnd = pAI->m_pTarget->m_vPos;
        vEnd.z += pAI->m_pTarget->m_pModel->GetHeight();

        CRaycastResult rayResult;
        rayResult.m_nMask60 = 2;
        rayResult.m_nFlags58 = 0;

        float fRadius = pCreature->GetRadius();
        if (g_pAppManager->GetWorld()->GetPathfinder()->Raycast(&vStart, &vEnd, &fRadius, fSelfHeight, &rayResult, pCreature->m_oidSelf, 0) != 1 &&
            rayResult.m_oidHit != pAI->m_pTarget->m_oidSelf.m_nId)
        {
            pAI->MoveCloser(fTargetDist - fMinRange);
            pAI->m_bBlockedLOS = 1;
        }
    }

    if (!pAI->m_bBlockedLOS && !pAI->m_bStrafing) {
        CCreature* pNearby = pAI->FindNearbyAlly(1.5f);
        if (pNearby) {
            int nRel = pCreature->m_faction.GetRelation(pNearby, 1);
            if (nRel == 3 || nRel == 4) {
                if (!pAI->m_nField10 && pAI->RollChance(0.5f)) {
                    PopPlan(m_nCount - 1);
                    return 0;
                }

                float fDist = VectorLength(VectorSub(pNearby->m_vPos, pCreature->m_vPos));
                float fStrafeDist = ((float)rand() * 3.051851e-05f) * fDist + 0.5f;

                switch (pAI->ChooseStrafeSide(pNearby->m_vPos, pCreature->m_vFacing, 1)) {
                case 2:
                    pAI->Strafe(pCreature->GetRadius() + fStrafeDist, 0);
                    break;
                case 3:
                    pAI->Strafe(pCreature->GetRadius() + fStrafeDist, 1);
                    break;
                }
                pAI->m_bStrafing = 1;
                return 0;
            }
        }
    }

    return 0;
}
