// Function: je_game_00453e50
// Address:  0x00453e50 (331 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:47:57.456Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00453e50
/*
 * Notes:
 * CCollisionHierarchy::TestCollision (0x00453e50, 331 bytes) recursively tests a hierarchical set of combat/character collision volumes against a target CCollisionHierarchy under a bitmask selecting active child sub-hierarchies and local volumes, returning a bitmask of hit volumes on the target.
 * 
 * Parameters:
 * - this (CCollisionHierarchy*, ecx): Source collision hierarchy holding m_pVolumes (+0x14, CCollisionVolume**), m_nVolumeCount (+0x18, int32_t), and m_aChildren (+0x1C, CExoArrayList<CCollisionHierarchy*>).
 * - pOther (CCollisionHierarchy*): Target hierarchy whose volumes (m_pVolumes +0x14, m_nVolumeCount +0x18) are tested for intersection.
 * - nMask (uint32_t): Selection mask; upper nibble (0xF0000000) triggers child recursion with 2-bit packed child masks starting at bit 30, while lower bits select local volumes one bit per index.
 * - fExtraRadius (float): Extra padding radius added to each source volume's GetRadius() result.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nHitMask = 0. If (nMask & 0xF0000000u) is nonzero, iterates i in [0, m_aChildren.m_nCount), extracts 2-bit child mask (nMask & (3u << (30 - i*2))) >> (30 - i*2), recursively calls m_aChildren[i]->TestCollision(pOther, nChildMask, fExtraRadius), ORs results into nHitMask, and clears the upper nibble via nMask ^= 0xF0000000u.
 * 2. If nHitMask == 0, iterates i from 0 while nMask != 0 && i < m_nVolumeCount (shifting nMask >>= 1 each step). Whenever (nMask & 1u) is set, marks m_pVolumes[i] via SetDebugState(1) [0x005e1660], computes fRadius = GetRadius() [0x005e1570] + fExtraRadius, and checks every non-null pOther->m_pVolumes[j] via IntersectsVolume(pOtherVol, fRadius, pOtherVol->GetRadius()) [0x005e3d80]. On hit, marks pOtherVol via SetDebugState(2) and sets bit (1u << j) in nHitMask.
 * 3. Returns nHitMask.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 /G7 strength-reduces the child loop's i < 0 bounds assert inside CExoArrayList::operator[] to cmp ebp, 0x1e; jg (using induction variable ebp = 30 - 2*i). Wrapping the local volume loop in if (nHitMask == 0) keeps nHitMask live in eax from the initial xor eax, eax across all early exits.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

class CAssertLog {
public:
    void AssertFailed(int32_t nLine, const char* szFile, int32_t nCode);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CAssertLog* m_pAssertLog;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pElements;

    T& operator[](int32_t nIdx) {
        if (nIdx < 0 || nIdx >= m_nCount) {
            g_pExoBase->m_pAssertLog->AssertFailed(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIdx];
    }
};

class CCollisionVolume {
public:
    void SetDebugState(int32_t nState);
    float GetRadius();
    int32_t IntersectsVolume(CCollisionVolume* pOther, float fRadius, float fOtherRadius);
};

class CCollisionHierarchy {
public:
    uint8_t m_pad00[0x14];
    CCollisionVolume** m_pVolumes;
    int32_t m_nVolumeCount;
    CExoArrayList<CCollisionHierarchy*> m_aChildren;

    uint32_t TestCollision(CCollisionHierarchy* pOther, uint32_t nMask, float fExtraRadius);
};

uint32_t CCollisionHierarchy::TestCollision(CCollisionHierarchy* pOther, uint32_t nMask, float fExtraRadius) {
    uint32_t nHitMask = 0;

    if (nMask & 0xF0000000u) {
        for (int32_t i = 0; i < m_aChildren.m_nCount; ++i) {
            int32_t nShift = 30 - i * 2;
            uint32_t nChildMask = (nMask & (3u << nShift)) >> nShift;
            nHitMask |= m_aChildren[i]->TestCollision(pOther, nChildMask, fExtraRadius);
        }
        nMask ^= 0xF0000000u;
    }

    if (nHitMask == 0) {
        for (int32_t i = 0; nMask != 0 && i < m_nVolumeCount; ++i, nMask >>= 1) {
            if (nMask & 1u) {
                CCollisionVolume* pVol = m_pVolumes[i];
                pVol->SetDebugState(1);
                float fRadius = pVol->GetRadius() + fExtraRadius;
                for (int32_t j = 0; j < pOther->m_nVolumeCount; ++j) {
                    CCollisionVolume* pOtherVol = pOther->m_pVolumes[j];
                    if (pOtherVol) {
                        if (pVol->IntersectsVolume(pOtherVol, fRadius, pOtherVol->GetRadius())) {
                            pOtherVol->SetDebugState(2);
                            nHitMask |= (1u << j);
                        }
                    }
                }
            }
        }
    }

    return nHitMask;
}
