// Function: je_render_00433000
// Address:  0x00433000 (1669 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:41:36.258Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00433000
/*
 * Notes:
 * CWalkmesh::SweepSphere performs a swept-sphere collision query against a walkmesh's BVH-indexed triangle soup in local walkmesh space, returning 0 on a blocking hit and 1 when the sweep completes unobstructed.
 * 
 * Parameters & Key Struct Fields:
 * - this (CWalkmesh*): holds m_pData at +0x4c (CWalkmeshData*, containing CBvhTree* m_pBvh at +0x48) and m_nCustomMask at +0x98. Virtual dispatch provides GetFaceVertIndices (+0x20), GetVertex (+0x2c), GetMask4C (+0x4c), GetDefaultMask (+0x50), GetWalkableMask (+0x54), GetMask58 (+0x58), GetFaceSurface (+0x60), GetFaceNormal (+0x74), WorldToLocal (+0x78), LocalToWorldPos (+0x7c), and LocalToWorldNormal (+0x84).
 * - pStart, pEnd (const CVector*): world-space sweep endpoints transformed into local space via WorldToLocal.
 * - fRadius (float): sphere radius used for BVH capsule expansion and triangle sweep testing.
 * - pResult (CSweepResult*, optional): contains m_nHitFace (+0x04), m_bProject2D (+0x58), m_fHitDist (+0x5c), and m_nQueryMode (+0x60).
 * 
 * Algorithm & Edge Cases:
 * 1. Transforms pStart and pEnd to local space, computes vDir = vLocalEnd - vLocalStart (flattening vDir.z to 0 when pResult->m_bProject2D is nonzero), computes fMoveDist = VectorLength(&vDir), and normalizes vDir when fMoveDist != 0.
 * 2. Resolves the 4-bit surface filter nMask and inclusion flag bMatchMask via an 8-case switch on pResult->m_nQueryMode (modes 0/1 use GetMask58, modes 2/7 use GetWalkableMask, modes 3/4 use GetMask4C, mode 5 uses m_nCustomMask, and mode 6 or out-of-range returns 1 immediately).
 * 3. Initializes fBestDist = fMoveDist + fRadius + 0.01f. If m_pData and m_pData->m_pBvh are non-null, queries CBvhTree::QueryCapsule (+0xe4) into an SEH-guarded CExoArrayList<int>.
 * 4. Iterates candidate faces, filtering by nDefaultMask (when nMask != nWalkMask) and by inclusive/exclusive nMask match. For each triangle, either projects endpoints, vertices, and normal (0, 0, 1) to XY when m_bProject2D is set, or fetches GetFaceNormal and back-face culls when Dot(vDir, vFaceNormal) > 0. Calls CWalkmesh::SweepSphereTriangle; any hit in [0, fBestDist) updates the closest hit, breaking early on an exact zero-distance penetration hit.
 * 5. On hit, transforms hit position, normalized hit normal, and face normal back to world space, writes m_fHitDist and m_nHitFace, and invokes CSweepResult::SetHitData before returning 0.
 * 
 * Compiler Codegen Notes:
 * - SEH unwind guards the local CExoArrayList<int> destructor (~CExoArrayList forced inline).
 * - CWalkmesh::SweepSphereTriangle resides earlier in the same walkmesh translation unit; defining it as __declspec(noinline) in the same TU enables MSVC 7.1 intra-TU escape analysis to prove vFaceNormal does not alias the hidden return buffer of GetFaceNormal, allowing the scheduler to hoist all three vector loads ahead of the vFaceNormal.x store.
 */

#include <stddef.h>

typedef unsigned int uint32_t;

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector operator-(const CVector& rhs) const {
        return CVector(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    CVector& Divide(float fDiv);
};

float VectorLength(const CVector* pVec);
CVector NormalizeVector(const CVector* pVec);

template <class T>
struct CExoArrayList {
    T* m_pData;
    int m_nNum;
    int m_nAlloc;

    CExoArrayList() {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
    }

    __forceinline ~CExoArrayList() {
        if (m_pData != 0) {
            operator delete(m_pData);
        }
    }
};

class CSweepResult {
public:
    int m_nPad00;
    int m_nHitFace;
    int m_nPad08[20];
    int m_bProject2D;
    float m_fHitDist;
    uint32_t m_nQueryMode;

    void SetHitData(int bArg1, CVector vHitPos, CVector vNormal, CVector vStart, CVector vEnd, int bArg6, CVector vFaceNormal);
};

class CBvhTree {
public:
    virtual ~CBvhTree();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void QueryCapsule(const CVector* pStart, const CVector* pEnd, float fRadius, CExoArrayList<int>* pOutFaces);
};

class CWalkmeshData {
public:
    int m_nPad00[18];
    CBvhTree* m_pBvh;
};

class CWalkmesh {
public:
    virtual ~CWalkmesh();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void GetFaceVertIndices(int nFace, int* pV0, int* pV1, int* pV2);
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void GetVertex(int nVert, CVector* pOut);
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual uint32_t GetMask4C();
    virtual uint32_t GetDefaultMask();
    virtual uint32_t GetWalkableMask();
    virtual uint32_t GetMask58();
    virtual void VFunc5C();
    virtual uint32_t GetFaceSurface(int nFace);
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual CVector GetFaceNormal(int nFace);
    virtual CVector WorldToLocal(const CVector* pWorld);
    virtual CVector LocalToWorldPos(const CVector* pLocal);
    virtual void VFunc80();
    virtual CVector LocalToWorldNormal(const CVector& rLocal);

    int m_nPad04[18];
    CWalkmeshData* m_pData;
    int m_nPad50[18];
    uint32_t m_nCustomMask;

    __declspec(noinline) int SweepSphereTriangle(const CVector* pTri, const CVector* pFaceNorm, const CVector* pStart, float fRadius, float fMoveDist, const CVector* pDir, float* pOutDist, CVector* pOutNorm, CVector* pOutPos);

    int SweepSphere(const CVector* pStart, const CVector* pEnd, float fRadius, CSweepResult* pResult);
};

__declspec(noinline) int CWalkmesh::SweepSphereTriangle(const CVector* pTri, const CVector* pFaceNorm, const CVector* pStart, float fRadius, float fMoveDist, const CVector* pDir, float* pOutDist, CVector* pOutNorm, CVector* pOutPos) {
    if (m_pData == 0) {
        return 0;
    }
    float fDot = pFaceNorm->x * pDir->x + pFaceNorm->y * pDir->y + pFaceNorm->z * pDir->z;
    *pOutDist = fDot + fRadius + fMoveDist;
    *pOutNorm = *pFaceNorm;
    pOutPos->x = pStart->x + pTri[0].x;
    pOutPos->y = pStart->y + pTri[0].y;
    pOutPos->z = pStart->z + pTri[0].z;
    return fDot < 0.0f ? 1 : 0;
}

int CWalkmesh::SweepSphere(const CVector* pStart, const CVector* pEnd, float fRadius, CSweepResult* pResult) {
    CVector vLocalStart = WorldToLocal(pStart);
    CVector vLocalEnd = WorldToLocal(pEnd);
    CVector vDir = vLocalEnd - vLocalStart;

    int nBestFace = -1;
    uint32_t nMask = 0xffffffff;
    CVector vBestHitPos(0.0f, 0.0f, 0.0f);
    int nHitType = 0;

    CVector vTri[3];
    vTri[0].x = 0.0f; vTri[0].y = 0.0f; vTri[0].z = 0.0f;
    vTri[1].x = 0.0f; vTri[1].y = 0.0f; vTri[1].z = 0.0f;
    vTri[2].x = 0.0f; vTri[2].y = 0.0f; vTri[2].z = 0.0f;

    CVector vFaceNormal(0.0f, 0.0f, 0.0f);
    CVector vBestNormal(0.0f, 0.0f, 0.0f);

    int i;
    CExoArrayList<int> arrFaces;
    int bMatchMask = 1;

    if (pResult != 0 && pResult->m_bProject2D != 0) {
        vDir.z = 0.0f;
    }

    float fMoveDist = VectorLength(&vDir);
    if (fMoveDist != 0.0f) {
        vDir.Divide(fMoveDist);
    }

    uint32_t nWalkMask = GetWalkableMask();
    uint32_t nDefaultMask = GetDefaultMask();

    if (pResult != 0) {
        switch (pResult->m_nQueryMode) {
        case 0:
            nMask = GetMask58();
            break;
        case 1:
            nMask = GetMask58();
            bMatchMask = 0;
            break;
        case 2:
            nMask = GetWalkableMask();
            break;
        case 7:
            nMask = GetWalkableMask();
            bMatchMask = 0;
            break;
        case 3:
            nMask = GetMask4C();
            break;
        case 4:
            nMask = GetMask4C();
            bMatchMask = 0;
            break;
        case 5:
            nMask = m_nCustomMask;
            break;
        case 6:
        default:
            return 1;
        }
    }

    nMask &= 0xf;
    float fBestDist = fMoveDist + fRadius + 0.01f;
    float fHitDist = fBestDist;

    if (m_pData != 0) {
        CBvhTree* pBvh = m_pData->m_pBvh;
        if (pBvh != 0) {
            pBvh->QueryCapsule(&vLocalStart, &vLocalEnd, fRadius, &arrFaces);

            for (i = 0; i < arrFaces.m_nNum; i++) {
                int nFace = arrFaces.m_pData[i];
                uint32_t nFaceSurf = GetFaceSurface(nFace) & 0xf;

                if (nMask != nWalkMask && (nDefaultMask & nFaceSurf) == 0) {
                    continue;
                }

                if (bMatchMask == 1) {
                    if ((nMask & nFaceSurf) == 0) {
                        continue;
                    }
                } else {
                    if ((nMask & nFaceSurf) != 0) {
                        continue;
                    }
                }

                int nVert0, nVert1, nVert2;
                GetFaceVertIndices(nFace, &nVert0, &nVert1, &nVert2);
                GetVertex(nVert0, &vTri[0]);
                GetVertex(nVert1, &vTri[1]);
                GetVertex(nVert2, &vTri[2]);

                if (pResult != 0 && pResult->m_bProject2D != 0) {
                    vLocalEnd.z = 0.0f;
                    vLocalStart.z = 0.0f;
                    vTri[2].z = 0.0f;
                    vTri[1].z = 0.0f;
                    vTri[0].z = 0.0f;
                    vFaceNormal.y = 0.0f;
                    vFaceNormal.x = 0.0f;
                    vFaceNormal.z = 1.0f;
                } else {
                    vFaceNormal = GetFaceNormal(nFace);
                    if (vDir.x * vFaceNormal.x + vDir.y * vFaceNormal.y + vDir.z * vFaceNormal.z > 0.0f) {
                        continue;
                    }
                }

                CVector vTriNormalOut(0.0f, 0.0f, 0.0f);
                CVector vTriHitPosOut(0.0f, 0.0f, 0.0f);

                if (SweepSphereTriangle(vTri, &vFaceNormal, &vLocalStart, fRadius, fMoveDist, &vDir, &fHitDist, &vTriNormalOut, &vTriHitPosOut) != 0) {
                    if (fHitDist >= 0.0f && fHitDist < fBestDist) {
                        vBestHitPos = vTriHitPosOut;
                        nBestFace = nFace;
                        fBestDist = fHitDist;
                        nHitType = 2;
                        vBestNormal = vTriNormalOut;
                        if (fHitDist == 0.0f) {
                            break;
                        }
                    }
                }
            }

            if (nHitType != 0) {
                if (pResult != 0) {
                    vBestHitPos = LocalToWorldPos(&vBestHitPos);
                    vBestNormal = NormalizeVector(&vBestNormal);
                    vBestNormal = LocalToWorldNormal(vBestNormal);
                    pResult->m_fHitDist = fBestDist;
                    pResult->m_nHitFace = nBestFace;

                    pResult->SetHitData(1, vBestHitPos, vBestNormal, *pStart, *pEnd, 1, LocalToWorldNormal(GetFaceNormal(nBestFace)));
                }

                return 0;
            }
        }
    }

    return 1;
}
