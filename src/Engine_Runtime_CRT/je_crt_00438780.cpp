// Function: je_crt_00438780
// Address:  0x00438780 (324 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:20:09.262Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00438780
/*
 * Notes:
 * CAITargetScanner::FindHostileInRange (Engine_Runtime_CRT.cpp, 0x00438780) locates the first living hostile creature within fMaxRange of m_pOwner in the active area, falling back to a range check against the player creature if no area candidate matches.
 * 
 * Parameters (__thiscall, ret 0x4):
 * - this (ECX): CAITargetScanner storing m_pOwner (CGameCreature*) at offset +0x04.
 * - fMaxRange (esp+0x4): maximum Euclidean distance threshold.
 * 
 * Algorithm and side effects:
 * 1. Retrieves pWorld = g_pAppManager->m_pWorld (+0xA0) and extracts the active area index from pWorld->GetCurrentArea()->m_oidSelf (+0x08) via the global/local CObjectId bitmask and shift globals (0x006E8350..0x006E836C).
 * 2. Copies m_pOwner->m_vPosition (+0x44) into local vOrigin and iterates objects of type 2 in the current area via GetFirstAreaObject (0x00461200) and GetNextAreaObject (0x00460410) using stack iterator nIter.
 * 3. For each candidate pCandidate, skips self (pCandidate == m_pOwner), non-hostile actors (!m_pOwner->IsHostileTo(pCandidate), 0x004BDCE0), and actors whose virtual GetCreatureState() (vtable +0x7C) has m_nLifeState (+0x08) == 5 (dead/disabled).
 * 4. Computes VectorMagnitude(vOrigin - pCandidate->m_vPosition) (0x005C0960); if <= fMaxRange, returns pCandidate immediately.
 * 5. If the area scan completes without a match, queries g_pAppManager->m_pWorld->GetPlayerCreature() (0x00424700) and returns pPlayer if within fMaxRange, else NULL.
 * 
 * Codegen notes:
 * Returning CVector3(x - rhs.x, y - rhs.y, z - rhs.z) from inline operator- and passing the temporary directly to VectorMagnitude(const CVector3&) reuses a single 12-byte stack temp for both distance checks, yielding the exact 0x1C local frame and 100% instruction match.
 */

extern uint32_t g_nObjectIdGlobalFlag;
extern uint32_t g_nObjectIdGlobalMask;
extern uint32_t g_nObjectIdGlobalShift;
extern uint32_t g_nObjectIdLocalMask;
extern uint32_t g_nObjectIdLocalShift;

struct CObjectId {
    uint32_t m_nId;

    uint32_t GetIndex() const
    {
        if (m_nId & g_nObjectIdGlobalFlag) {
            return (m_nId & g_nObjectIdGlobalMask) >> g_nObjectIdGlobalShift;
        }
        return (m_nId & g_nObjectIdLocalMask) >> g_nObjectIdLocalShift;
    }
};

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    CVector3 operator-(const CVector3& rhs) const
    {
        return CVector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

extern float __cdecl VectorMagnitude(const CVector3& vVec);

class CAreaObject {
public:
    uint32_t m_pad00[2];
    CObjectId m_oidSelf; // 0x08

    const CObjectId& GetObjectId() const { return m_oidSelf; }
};

class CCreatureState {
public:
    uint32_t m_pad00[2];
    int m_nLifeState; // 0x08
};

class CGameCreature {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual CCreatureState* GetCreatureState(); // +0x7C (slot 31)

    uint32_t m_pad04[(0x44 - 0x04) / 4];
    CVector3 m_vPosition; // 0x44

    int IsHostileTo(CGameCreature* pOther);
    const CVector3& GetPosition() const { return m_vPosition; }
};

class CWorldManager {
public:
    CAreaObject* GetCurrentArea();
    CGameCreature* GetFirstAreaObject(uint32_t nAreaIndex, int nObjectType, uint32_t* pIter);
    CGameCreature* GetNextAreaObject(uint32_t nAreaIndex, int nObjectType, uint32_t* pIter);
    CGameCreature* GetPlayerCreature();
};

class CAppManager {
public:
    uint32_t m_pad00[0xA0 / 4];
    CWorldManager* m_pWorld; // 0xA0
};

extern CAppManager* g_pAppManager;

class CAITargetScanner {
public:
    uint32_t m_pad00;
    CGameCreature* m_pOwner; // 0x04

    CGameCreature* FindHostileInRange(float fMaxRange);
};

CGameCreature* CAITargetScanner::FindHostileInRange(float fMaxRange)
{
    CWorldManager* pWorld = g_pAppManager->m_pWorld;
    uint32_t nAreaIndex = pWorld->GetCurrentArea()->GetObjectId().GetIndex();
    CVector3 vOrigin = m_pOwner->GetPosition();

    uint32_t nIter;
    CGameCreature* pCandidate = pWorld->GetFirstAreaObject(nAreaIndex, 2, &nIter);
    while (pCandidate != 0) {
        if (pCandidate != m_pOwner &&
            m_pOwner->IsHostileTo(pCandidate) &&
            pCandidate->GetCreatureState()->m_nLifeState != 5)
        {
            if (VectorMagnitude(vOrigin - pCandidate->m_vPosition) <= fMaxRange) {
                return pCandidate;
            }
        }
        pCandidate = pWorld->GetNextAreaObject(nAreaIndex, 2, &nIter);
    }

    CGameCreature* pPlayer = g_pAppManager->m_pWorld->GetPlayerCreature();
    if (VectorMagnitude(vOrigin - pPlayer->m_vPosition) <= fMaxRange) {
        return pPlayer;
    }

    return 0;
}
