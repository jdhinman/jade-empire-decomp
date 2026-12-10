// Function: je_ui_004c1ba0
// Address:  0x004c1ba0 (292 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:12:59.381Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_004c1ba0
/*
 * Notes:
 * CCreatureObject::FindNearestFactionEnemy (UI_GUI_Menus.cpp, 0x004c1ba0, 292 bytes) scans all factions tracked by this creature's faction list and returns the CObjectId of the closest valid hostile creature (or OBJECT_INVALID if none qualify).
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CCreatureObject* instance:
 *   - +0x08: m_oidSelf (uint32_t) self object ID used to skip self-matches.
 *   - +0x44: m_vPosition (CFloatVec3) 3D world position for Euclidean distance calculations.
 *   - +0x550: m_pFactionList (CFactionList*) with faction count at +0x00 and GetFaction(i, 1).
 * - CFactionEntry: m_pMembers (+0x1B8, CFactionMemberList*) holding member count at +0x28 and GetMemberOid(j) returning CObjectId via sret.
 * - Return value: CObjectId (4-byte wrapper with self-checking copy constructor, returned via hidden sret pointer, ret 0x4).
 * 
 * Algorithm & Side Effects:
 * Initializes oidBest = g_oidInvalid and fBestDist = FLT_MAX. For each faction i in [0, m_pFactionList->m_nCount), fetches pFaction = GetFaction(i, 1); if non-null with a valid member list, iterates j in [0, m_pMembers->m_nCount), resolves pCreature via g_pAppManager->GetObjectArray()->GetCreatureById(GetMemberOid(j)), and if pCreature is non-null, not self, and passes IsValidEnemy(pCreature), computes fDist = Vec3Length(m_vPosition - pCreature->m_vPosition). Updates fBestDist and oidBest whenever fDist < fBestDist, then returns oidBest.
 * 
 * Compiler Codegen Notes:
 * Modeling CObjectId with a self-checking copy constructor (if (this != &other) m_nId = other.m_nId) reproduces both the sret calling convention on GetMemberOid/FindNearestFactionEnemy and the exact epilogue cmp eax, ecx self-guard, while caching pArray = g_pAppManager->GetObjectArray() in esi before GetMemberOid(j) matches all 93 instructions.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;

    CObjectId() {}
    CObjectId(uint32_t nId) : m_nId(nId) {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline CFloatVec3 operator-(const CFloatVec3& a, const CFloatVec3& b) {
    return CFloatVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

extern float __cdecl Vec3Length(const CFloatVec3& v);
extern CObjectId g_oidInvalid;

class CFactionMemberList {
public:
    uint8_t m_pad00[0x28];
    int32_t m_nCount;

    CObjectId GetMemberOid(int32_t nIndex);
};

class CFactionEntry {
public:
    uint8_t m_pad00[0x1B8];
    CFactionMemberList* m_pMembers;
};

class CFactionList {
public:
    int32_t m_nCount;

    CFactionEntry* GetFaction(int32_t nIndex, int32_t bFlag);
};

class CCreatureObject;

class CObjectArray {
public:
    CCreatureObject* GetCreatureById(const CObjectId& oid);
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CObjectArray* m_pObjectArray;

    CObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pAppManager;

class CCreatureObject {
public:
    uint8_t m_pad00[0x08];
    uint32_t m_oidSelf;
    uint8_t m_pad0C[0x38];
    CFloatVec3 m_vPosition;
    uint8_t m_pad50[0x500];
    CFactionList* m_pFactionList;

    int32_t IsValidEnemy(CCreatureObject* pOther);
    CObjectId FindNearestFactionEnemy();
};

CObjectId CCreatureObject::FindNearestFactionEnemy() {
    CObjectId oidBest;
    float fBestDist = 3.4028234663852886e+38f;
    oidBest = g_oidInvalid;

    for (int32_t i = 0; i < m_pFactionList->m_nCount; ++i) {
        CFactionEntry* pFaction = m_pFactionList->GetFaction(i, 1);
        if (pFaction && pFaction->m_pMembers) {
            for (int32_t j = 0; j < pFaction->m_pMembers->m_nCount; ++j) {
                CObjectArray* pArray = g_pAppManager->GetObjectArray();
                CCreatureObject* pCreature = pArray->GetCreatureById(pFaction->m_pMembers->GetMemberOid(j));
                if (pCreature && pCreature->m_oidSelf != m_oidSelf && IsValidEnemy(pCreature)) {
                    float fDist = Vec3Length(m_vPosition - pCreature->m_vPosition);
                    if (fDist < fBestDist) {
                        fBestDist = fDist;
                        oidBest.m_nId = pCreature->m_oidSelf;
                    }
                }
            }
        }
    }

    return oidBest;
}
