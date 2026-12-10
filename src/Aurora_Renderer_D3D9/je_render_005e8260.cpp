// Function: je_render_005e8260
// Address:  0x005e8260 (385 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:59:17.038Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e8260
/*
 * Notes:
 * CAurSceneGraph::RaycastBuckets performs a raycast intersection query across all five global render buckets, filtering out hidden, excluded, or material-flagged meshes and returning the closest hit record.
 * 
 * Parameters: CVector3 vStart (ray origin, passed by value), CVector3 vEnd (initial ray endpoint, passed by value and updated in-place via &vEnd on closer hits), CVector3* pOutHit (optional output vector receiving the final hit point), SRaycastParams* pParams (raycast filter configuration with excluded mesh array at +0x4C/+0x50 and m_bSkipBit2 byte flag at +0xA0).
 * 
 * Key globals and fields: g_aRenderBuckets[5] (array of five 12-byte CAuroraArray<CAurRenderable*> buckets) and CAurSceneGraph::m_aBucketFlags[5] (+0x48, parallel array of per-entry flag arrays where -2 skips the entry). Each CAurRenderable is downcast by -0x10 via multiple inheritance to CAurMeshNode, whose SMaterialFlags* m_pMaterial resides at +0x44 (with bitflags word at +0x50), HasType(int) at vtable +0x60, and IntersectRay at vtable +0xD8.
 * 
 * Algorithm: Iterates buckets 0..4 and entries 0..m_nCount-1. Skips entries with bucket flag -2 or !IsVisible(). Downcasts to CAurMeshNode* and rejects meshes whose m_pMaterial sets bit 0, HasType(4) is true, bit 1 is set, bit 7 is set, or (pParams->m_bSkipBit2 && bit 2 is set), as well as any mesh present in pParams->m_aExcluded. Calls pMesh->IntersectRay(vStart, vEnd, &vEnd, pParams) and records any non-null hit result. After all buckets finish, writes *pOutHit = vEnd if both pHit and pOutHit are non-null, and returns pHit.
 * 
 * Compiler codegen details: MSVC 7.1 emits the null-preserving -0x10 secondary-base downcast (test eax,eax; je; lea esi,[eax-0x10]), inlines the counting Contains loop over pParams->m_aExcluded, and passes both vStart and vEnd by value onto the stack before vtable +0xD8.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

template <class T>
class CAuroraArray {
public:
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;

    int Contains(T item) const {
        int nFound = 0;
        for (int i = 0; i < m_nCount; ++i) {
            if (m_pElements[i] == item) {
                nFound++;
            }
        }
        return nFound;
    }
};

inline bool HasBit(unsigned short w, int k) { return ((w >> k) & 1) != 0; }
struct SMaterialFlags {
    int m_nPad0[20];
    unsigned short m_nFlags;
    bool IsBit0() const { return (m_nFlags & 1) != 0; }
    bool IsBit2() const { return ((m_nFlags >> 2) & 1) != 0; }
};

class CAurMeshNode;

struct SRaycastParams {
    int m_nPad0[19];
    CAuroraArray<CAurMeshNode*> m_aExcluded;
    int m_nPad58[18];
    unsigned char m_bSkipBit2;
};

class CAurNodeBase {
public:
    virtual void V00();
    int m_nBasePad[3];
};

class CAurRenderable {
public:
    virtual void R00(); virtual void R04(); virtual void R08(); virtual void R0C();
    virtual void R10(); virtual void R14(); virtual void R18(); virtual void R1C();
    virtual void R20();
    virtual bool IsVisible();
};

class CAurMeshNode : public CAurNodeBase, public CAurRenderable {
public:
    virtual void M04(); virtual void M08(); virtual void M0C();
    virtual void M10(); virtual void M14(); virtual void M18(); virtual void M1C();
    virtual void M20(); virtual void M24(); virtual void M28(); virtual void M2C();
    virtual void M30(); virtual void M34(); virtual void M38(); virtual void M3C();
    virtual void M40(); virtual void M44(); virtual void M48(); virtual void M4C();
    virtual void M50(); virtual void M54(); virtual void M58(); virtual void M5C();
    virtual bool HasType(int nType);
    virtual void M64(); virtual void M68(); virtual void M6C();
    virtual void M70(); virtual void M74(); virtual void M78(); virtual void M7C();
    virtual void M80(); virtual void M84(); virtual void M88(); virtual void M8C();
    virtual void M90(); virtual void M94(); virtual void M98(); virtual void M9C();
    virtual void MA0(); virtual void MA4(); virtual void MA8(); virtual void MAC();
    virtual void MB0(); virtual void MB4(); virtual void MB8(); virtual void MBC();
    virtual void MC0(); virtual void MC4(); virtual void MC8(); virtual void MCC();
    virtual void MD0(); virtual void MD4();
    virtual void* IntersectRay(CVector3 vStart, CVector3 vEnd, CVector3* pOutHit, SRaycastParams* pParams);

    int m_nPad14[12];
    SMaterialFlags* m_pMaterial;
};

extern CAuroraArray<CAurRenderable*> g_aRenderBuckets[5];

class CAurSceneGraph {
public:
    int m_nPad0[18];
    CAuroraArray<int> m_aBucketFlags[5];

    void* RaycastBuckets(CVector3 vStart, CVector3 vEnd, CVector3* pOutHit, SRaycastParams* pParams);
};

void* CAurSceneGraph::RaycastBuckets(CVector3 vStart, CVector3 vEnd, CVector3* pOutHit, SRaycastParams* pParams) {
    void* pHit = 0;
    for (int nBucket = 0; nBucket < 5; ++nBucket) {
        for (int i = 0; i < g_aRenderBuckets[nBucket].m_nCount; ++i) {
            if (m_aBucketFlags[nBucket].m_pElements[i] == -2) {
                continue;
            }
            if (!g_aRenderBuckets[nBucket].m_pElements[i]->IsVisible()) {
                continue;
            }
            CAurMeshNode* pMesh = static_cast<CAurMeshNode*>(g_aRenderBuckets[nBucket].m_pElements[i]);
            if (pMesh->m_pMaterial != 0) {
                if (pMesh->m_pMaterial->IsBit0()) {
                    continue;
                }
                if (pMesh->HasType(4)) {
                    continue;
                }
                unsigned short wFlags = pMesh->m_pMaterial->m_nFlags;
                if (HasBit(wFlags, 1)) {
                    continue;
                }
                bool b7 = (pMesh->m_pMaterial != 0) ? (((wFlags >> 7) & 1) != 0) : false;
                if (b7) {
                    continue;
                }
            }
            if (pParams->m_bSkipBit2 != 0 && pMesh->m_pMaterial != 0 && pMesh->m_pMaterial->IsBit2()) {
                continue;
            }
            if (pParams->m_aExcluded.Contains(pMesh) != 0) {
                continue;
            }
            void* pResult = pMesh->IntersectRay(vStart, vEnd, &vEnd, pParams);
            if (pResult != 0) {
                pHit = pResult;
            }
        }
    }
    if (pHit != 0 && pOutHit != 0) {
        *pOutHit = vEnd;
    }
    return pHit;
}
