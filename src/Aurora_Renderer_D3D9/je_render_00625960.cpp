// Function: je_render_00625960
// Address:  0x00625960 (1822 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T03:02:53.326Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00625960
/*
 * Notes:
 * Computes per-face or smooth-group vertex normals, secondary UV channel propagation, axis-aligned bounding box, centroid, and bounding sphere radius for an Aurora trimesh geometry node (`CAuroraTrimeshGeom::ComputeNormalsAndBounds`) in `Aurora_Renderer_D3D9.cpp`.
 * 
 * Behavior and layout:
 * - Calls `m_pMeshData->ComputeFaceData()` (`0x5abf00`, `m_pMeshData` at `+0xa8`). If UV channel 1 is not yet populated (`!HasUVChannel(1)` at `0x59de40`) and `HasSecondaryUV()` (`0x59de70`) is true, copies primary face UV index pointers (`STrimeshFace::m_pUVIdx` at `+0x08`, face stride `0x20`) into UV channel 1 via `SetUVChannel` (`0x59cee0`) and marks channel 1 present (`SetUVChannelFlag` at `0x59de20`).
 * - Calls `PrepareNormals()` (`0x6257d0`), then branches on flat-shaded mode (`m_bFlatShaded != 0` at `+0x76` && `!IsSkinOrSpecial()` at `0x59d2d0` && `g_bAllowFlatNormals != 0` at `0x70b1f0`): in flat mode computes one triangle normal per face via `ComputeTriangleNormal` (`0x5c41e0`), assigns all 3 corner `m_pNormIdx` entries to the new index, and appends to `m_aNormals` (`CExoArrayList<CVector>` at `m_pMeshData + 0x84`, growing via `0x59a1d0`).
 * - Otherwise computes smooth-group averaged normals: for each face `f` and corner `c`, checks earlier faces `fPrev < f` sharing any bit of `m_nSmoothGroup` (`+0x18`) and vertex index (via reverse 3-corner scan) to reuse an already-computed normal index; otherwise sums `CrossProduct(v1 - v0, v2 - v1)` (`0x5c0c00`) across all faces `fNext >= f` sharing smoothing group and vertex, normalizes (`0x5c0a70`) or falls back to `g_vDefaultNormal` (`0x75d0cc`, `(1, 0, 0)`), and appends to `m_aNormals`.
 * - Runs `PostProcessFlatNormals()` (`0x6209b0`) when flat-shaded, then scans `m_aVerts` (`m_pMeshData + 0x00`) to compute `m_vBoxMin` (`+0x48`), `m_vBoxMax` (`+0x54`), `m_vCenter` (`+0x64`, mean vertex position), and `m_fRadius` (`+0x60`, max Euclidean distance from `m_vCenter`).
 * 
 * Modding notes: `m_bFlatShaded` (`+0x76`) and global `g_bAllowFlatNormals` (`0x70b1f0`) toggle flat versus smoothing-group normals; zero-area degenerate smooth groups fall back cleanly to `g_vDefaultNormal`.
 */

#include "je_common.h"

struct CVector;
float VectorLength(CVector* v);

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    __forceinline CVector operator-(const CVector& o) const {
        return CVector(x - o.x, y - o.y, z - o.z);
    }
    __forceinline CVector operator+(const CVector& o) const {
        CVector r;
        r.x = x + o.x;
        r.y = y + o.y;
        r.z = z + o.z;
        return r;
    }
    __forceinline void operator+=(const CVector& o) {
        x += o.x;
        y += o.y;
        z += o.z;
    }
    __forceinline CVector operator/(float s) const {
        if (s != 0.0f) {
            float inv = 1.0f / s;
            CVector r;
            r.x = inv * x;
            r.y = y * inv;
            r.z = z * inv;
            return r;
        }
        return *this;
    }
    void Normalize();
};

inline float VectorDistance(const CVector& a, const CVector& b) {
    CVector d;
    d.x = a.x - b.x;
    d.y = a.y - b.y;
    d.z = a.z - b.z;
    return VectorLength(&d);
}

CVector ComputeTriangleNormal(const CVector& v0, const CVector& v1, const CVector& v2);
CVector CrossProduct(const CVector& a, const CVector& b);

extern int32_t g_bAllowFlatNormals;
extern CVector g_vDefaultNormal;

struct STrimeshFace {
    int32_t* m_pVertIdx;
    int32_t* m_pNormIdx;
    int32_t* m_pUVIdx;
    uint8_t pad0c[0x0c];
    uint32_t m_nSmoothGroup;
    uint32_t pad1c;

    void SetUVChannel(int nChan, int32_t* pIndices);

    __forceinline int FindVertex(int32_t nVert) const {
        int k = 3;
        while (k != 0) {
            --k;
            if (m_pVertIdx[k] == nVert) {
                return k;
            }
        }
        return -1;
    }
};

template <typename T>
struct CExoArrayList {
    T* m_pData;
    int32_t m_nCount;
    int32_t m_nAllocated;

    void Allocate(int32_t nSize);

    __forceinline void Add(const T& elem) {
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 8);
        }
        m_pData[m_nCount] = elem;
        m_nCount++;
    }
};

struct CAuroraMeshData {
    CExoArrayList<CVector> m_aVerts;
    uint8_t pad0c[0x48];
    CExoArrayList<STrimeshFace> m_aFaces;
    uint8_t pad60[0x24];
    CExoArrayList<CVector> m_aNormals;

    void ComputeFaceData();
    bool HasUVChannel(int nChan);
    void SetUVChannelFlag(int nChan);
};

struct CAuroraTrimeshGeom {
    uint8_t pad00[0x48];
    CVector m_vBoxMin;
    CVector m_vBoxMax;
    float m_fRadius;
    CVector m_vCenter;
    uint8_t pad70[0x06];
    int16_t m_bFlatShaded;
    uint8_t pad78[0x30];
    CAuroraMeshData* m_pMeshData;

    bool HasSecondaryUV();
    void PrepareNormals();
    bool IsSkinOrSpecial();
    void PostProcessFlatNormals();

    void ComputeNormalsAndBounds();
};

static inline float MinF(const float& a, const float& b) { return (a < b) ? a : b; }
static inline float MaxF(const float& a, const float& b) { return (a > b) ? a : b; }

void CAuroraTrimeshGeom::ComputeNormalsAndBounds() {
    int32_t nFaces = m_pMeshData->m_aFaces.m_nCount;
    CExoArrayList<STrimeshFace>& aFaces = m_pMeshData->m_aFaces;
    m_pMeshData->ComputeFaceData();

    if (!m_pMeshData->HasUVChannel(1) && HasSecondaryUV()) {
        for (int32_t i = 0; i < nFaces; ++i) {
            aFaces.m_pData[i].SetUVChannel(1, aFaces.m_pData[i].m_pUVIdx);
        }
        m_pMeshData->SetUVChannelFlag(1);
    }

    PrepareNormals();

    if (m_bFlatShaded != 0 && !IsSkinOrSpecial() && g_bAllowFlatNormals != 0) {
        for (int32_t i = 0; i < nFaces; ++i) {
            STrimeshFace& face = aFaces.m_pData[i];
            CVector v0 = m_pMeshData->m_aVerts.m_pData[face.m_pVertIdx[0]];
            CVector v1 = m_pMeshData->m_aVerts.m_pData[face.m_pVertIdx[1]];
            CVector v2 = m_pMeshData->m_aVerts.m_pData[face.m_pVertIdx[2]];
            CVector vNorm = ComputeTriangleNormal(v0, v1, v2);
            face.m_pNormIdx[0] = m_pMeshData->m_aNormals.m_nCount;
            face.m_pNormIdx[1] = m_pMeshData->m_aNormals.m_nCount;
            face.m_pNormIdx[2] = m_pMeshData->m_aNormals.m_nCount;
            m_pMeshData->m_aNormals.Add(vNorm);
        }
    } else {
        for (int32_t f = 0; f < m_pMeshData->m_aFaces.m_nCount; ++f) {
            uint32_t nSmooth = m_pMeshData->m_aFaces.m_pData[f].m_nSmoothGroup;
            for (int32_t c = 0; c < 3; ++c) {
                int32_t nVert = m_pMeshData->m_aFaces.m_pData[f].m_pVertIdx[c];
                int32_t nFoundCorner = -1;
                int32_t fPrev;
                for (fPrev = 0; fPrev < f; ++fPrev) {
                    if (m_pMeshData->m_aFaces.m_pData[fPrev].m_nSmoothGroup & nSmooth) {
                        nFoundCorner = m_pMeshData->m_aFaces.m_pData[fPrev].FindVertex(nVert);
                        if (nFoundCorner >= 0) {
                            break;
                        }
                    }
                }
                if (fPrev < f) {
                    m_pMeshData->m_aFaces.m_pData[f].m_pNormIdx[c] = m_pMeshData->m_aFaces.m_pData[fPrev].m_pNormIdx[nFoundCorner];
                    continue;
                }

                CVector vNormal(0.0f, 0.0f, 0.0f);
                for (int32_t fNext = f; fNext < m_pMeshData->m_aFaces.m_nCount; ++fNext) {
                    if (m_pMeshData->m_aFaces.m_pData[fNext].m_nSmoothGroup & nSmooth) {
                        if (m_pMeshData->m_aFaces.m_pData[fNext].FindVertex(nVert) >= 0) {
                            int32_t* pIdx = m_pMeshData->m_aFaces.m_pData[fNext].m_pVertIdx;
                            CVector v0 = m_pMeshData->m_aVerts.m_pData[pIdx[0]];
                            CVector v1 = m_pMeshData->m_aVerts.m_pData[pIdx[1]];
                            CVector v2 = m_pMeshData->m_aVerts.m_pData[pIdx[2]];
                            vNormal = vNormal + CrossProduct(v1 - v0, v2 - v1);
                        }
                    }
                }

                if (VectorLength(&vNormal) != 0.0f) {
                    vNormal.Normalize();
                } else {
                    vNormal = g_vDefaultNormal;
                }
                m_pMeshData->m_aFaces.m_pData[f].m_pNormIdx[c] = m_pMeshData->m_aNormals.m_nCount;
                m_pMeshData->m_aNormals.Add(vNormal);
            }
        }
    }

    if (m_bFlatShaded != 0 && !IsSkinOrSpecial() && g_bAllowFlatNormals != 0) {
        PostProcessFlatNormals();
    }

    CVector vSum(0.0f, 0.0f, 0.0f);
    if (m_pMeshData->m_aVerts.m_nCount > 0) {
        m_vBoxMin = m_pMeshData->m_aVerts.m_pData[0];
        m_vBoxMax = m_pMeshData->m_aVerts.m_pData[0];
    }
    for (int32_t i = 0; i < m_pMeshData->m_aVerts.m_nCount; ++i) {
        CVector& v = m_pMeshData->m_aVerts.m_pData[i];
        m_vBoxMin.x = MinF(m_vBoxMin.x, v.x);
        m_vBoxMin.y = MinF(m_vBoxMin.y, v.y);
        m_vBoxMin.z = MinF(m_vBoxMin.z, v.z);
        m_vBoxMax.x = MaxF(m_vBoxMax.x, v.x);
        m_vBoxMax.y = MaxF(m_vBoxMax.y, v.y);
        m_vBoxMax.z = MaxF(m_vBoxMax.z, v.z);
        vSum += v;
    }
    m_vCenter = vSum / (float)m_pMeshData->m_aVerts.m_nCount;
    for (int32_t i = 0; i < m_pMeshData->m_aVerts.m_nCount; ++i) {
        float fDist = VectorDistance(m_pMeshData->m_aVerts.m_pData[i], m_vCenter);
        if (fDist > m_fRadius) {
            m_fRadius = fDist;
        }
    }
}
