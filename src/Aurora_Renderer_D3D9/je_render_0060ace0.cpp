// Function: je_render_0060ace0
// Address:  0x0060ace0 (255 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:01:19.868Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060ace0
/*
 * Notes:
 * CAurCollisionQuery::TestRayIntersection performs a two-stage spatial intersection test along a ray endpoint in the Aurora D3D9 renderer/collision subsystem.
 * 
 * Parameters & Layout:
 * - __thiscall method taking (const CAurVector3& vDirection, const CAurVector3& vOrigin, void* pHitInfo), cleaning 0x0c bytes on return.
 * - Reads CAurCollisionVolume* from this->m_pVolume (+0x04) via inline GetVolume() and loads float m_fRadius at +0x3c.
 * - Allocates a 12-byte local CAurVector3 (vEndPoint) and two 12-byte CExoArrayList<void*> containers (aCandidates and aResults, layout: T* m_pElements, int32_t m_nNum, int32_t m_nArraySize) with SEH-tracked destructors calling delete[] when m_pElements != nullptr.
 * 
 * Algorithm & Side Effects:
 * - Computes vEndPoint = vDirection * GetVolume()->m_fRadius + vOrigin using x87 FPU instructions.
 * - Populates aCandidates via GatherCandidateNodes(&aCandidates, &vEndPoint), then narrows hits into aResults and writes hit output via FilterIntersectingNodes(&aResults, &aCandidates, &vEndPoint, pHitInfo).
 * - Returns true (al = 1) iff aResults.m_nNum > 0, freeing both temporary lists before returning.
 * 
 * Codegen:
 * - Accessing m_pVolume through inline GetVolume() shifts MSVC 7.1's round-robin scratch register phase by one slot so L38-L52 emit eax/ecx and edx/eax/ecx/edx identically to the original binary.
 */

#include "je_common.h"

struct CAurVector3 {
    float x, y, z;

    CAurVector3() {}
    CAurVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CAurVector3 operator*(float fScale) const {
        return CAurVector3(x * fScale, y * fScale, z * fScale);
    }

    CAurVector3 operator+(const CAurVector3& vOther) const {
        return CAurVector3(x + vOther.x, y + vOther.y, z + vOther.z);
    }
};

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int32_t m_nNum;
    int32_t m_nArraySize;

    CExoArrayList() {
        m_nNum = 0;
        m_nArraySize = 0;
        m_pElements = 0;
    }

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }
};

struct CAurCollisionVolume {
    uint8_t m_pad00[0x3c];
    float m_fRadius;
};

class CAurCollisionQuery {
public:
    uint32_t m_pad00;
    CAurCollisionVolume* m_pVolume;

    CAurCollisionVolume* GetVolume() const { return m_pVolume; }
    void GatherCandidateNodes(CExoArrayList<void*>* pCandidates, CAurVector3* pvPoint);
    void FilterIntersectingNodes(CExoArrayList<void*>* pResults, CExoArrayList<void*>* pCandidates, CAurVector3* pvPoint, void* pHitInfo);
    bool TestRayIntersection(const CAurVector3& vDirection, const CAurVector3& vOrigin, void* pHitInfo);
};

bool CAurCollisionQuery::TestRayIntersection(const CAurVector3& vDirection, const CAurVector3& vOrigin, void* pHitInfo) {
    CAurVector3 vEndPoint = vDirection * GetVolume()->m_fRadius + vOrigin;
    CExoArrayList<void*> aCandidates;
    CExoArrayList<void*> aResults;
    GatherCandidateNodes(&aCandidates, &vEndPoint);
    FilterIntersectingNodes(&aResults, &aCandidates, &vEndPoint, pHitInfo);
    return aResults.m_nNum > 0;
}
