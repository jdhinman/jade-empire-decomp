// Function: je_render_00621090
// Address:  0x00621090 (3269 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T22:51:59.617Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00621090
/*
 * Notes:
 * Computes a tangent-space basis for every face corner of a mesh and writes it into the mesh's vertex buffer. First pass, per face: edges and texture-coordinate differences give the two texture axes, which are normalised into a tangent and a binormal; their cross product is the face normal. If that normal points away from the first corner's stored vertex normal, binormal and normal are negated. The three vectors are the rows of one 3x3 matrix per face. Second pass, per face corner: every face is searched for a corner at the same position (VectorsEqual). It counts if it is the same face or shares a smoothing-group bit (+0x18 in the smooth face record). Each such face adds its matrix weighted by the corner angle, acos of the dot product of its two edge directions, clamped to -1..1. The three summed rows are normalised, the matrix is inverted, and its nine floats are written column by column at stride * vertex index + tangent field offset (+0xf0) + base vertex offset (+0xd8) from the locked buffer. Cost grows with the square of the face count. Smoothing groups therefore decide where shading seams appear. Names of classes, helpers and most fields are inferred.
 */

#include <new>
#include <math.h>

struct CVector {
    float x;
    float y;
    float z;

    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    inline CVector operator-(const CVector& o) const {
        return CVector(x - o.x, y - o.y, z - o.z);
    }

    inline CVector operator-() const {
        return CVector(-x, -y, -z);
    }

    inline CVector operator*(float f) const {
        return CVector(x * f, y * f, z * f);
    }

    inline CVector& operator+=(const CVector& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }

    void NormalizeInPlace(); // 0x5c0a70
};

struct CMatrix3x3 {
    CVector m_vRow0;
    CVector m_vRow1;
    CVector m_vRow2;

    CMatrix3x3()
        : m_vRow0(1.0f, 0.0f, 0.0f)
        , m_vRow1(0.0f, 1.0f, 0.0f)
        , m_vRow2(0.0f, 0.0f, 1.0f) {}
    CMatrix3x3(const CVector& r0, const CVector& r1, const CVector& r2)
        : m_vRow0(r0), m_vRow1(r1), m_vRow2(r2) {}

    CVector& operator[](int n) { return (&m_vRow0)[n]; }
    const CVector& operator[](int n) const { return (&m_vRow0)[n]; }
};

extern void ComputeTangentAxis(CVector& vOut, const CVector& vEdge1, const CVector& vEdge2, float fDelta1, float fDelta2); // 0x620df0
extern CVector NormalizeVector(const CVector& v); // 0x5c0b50
extern CVector CrossProduct(const CVector& a, const CVector& b); // 0x5c0c00
extern int VectorsEqual(const CVector& a, const CVector& b); // 0x5c2930
extern CMatrix3x3 InvertMatrix3x3(const CMatrix3x3& m); // 0x5c0f80

inline float DotProduct(const CVector& a, const CVector& b) {
    return a.x * b.x + (a.y * b.y + a.z * b.z);
}

template <class T>
struct CExoArrayList {
    T* m_pElement;
    int m_nNum;
    int m_nAllocatedSize;

    CExoArrayList() {
        m_nNum = 0;
        m_nAllocatedSize = 0;
        m_pElement = 0;
    }
    CExoArrayList(int nInitialSize) {
        m_nNum = 0;
        m_nAllocatedSize = 0;
        m_pElement = 0;
        Allocate(nInitialSize);
    }
    ~CExoArrayList() {
        if (m_pElement) {
            delete[] m_pElement;
        }
    }

    __declspec(noinline) void Allocate(int nSize) {
        if (nSize > m_nAllocatedSize) {
            T* pNew = new T[nSize];
            for (int idx = 0; idx < m_nNum; idx++) pNew[idx] = m_pElement[idx];
            if (m_pElement) delete[] m_pElement;
            m_pElement = pNew;
            m_nAllocatedSize = nSize;
        }
    }

    inline T& operator[](int idx) { return m_pElement[idx]; }
    inline void Add(T val) {
        if (m_nNum == m_nAllocatedSize) {
            Allocate(m_nAllocatedSize ? m_nAllocatedSize * 2 : 8);
        }
        m_pElement[m_nNum++] = val;
    }
};

struct CMeshFace {
    unsigned char m_pad00[0x14];
    short m_nVertIdx[3]; // +0x14, +0x16, +0x18
    unsigned char m_pad1a[0x2];
}; // size = 0x1c

struct CSmoothFaceInfo {
    unsigned char m_pad00[0x18];
    unsigned int m_nSmoothGroup; // +0x18
    unsigned char m_pad1c[0x4];
}; // size = 0x20

struct CMeshVertex {
    CVector m_vPos;              // +0x00
    CVector m_vTexCoord;         // +0x0c
    unsigned char m_pad18[0x24];
    CVector m_vNormal;           // +0x3c
};

struct CMeshGeometryData {
    unsigned char m_pad00[0x54];
    CSmoothFaceInfo* m_pSmoothFaces; // +0x54
    unsigned char m_pad58[0x38];
    CMeshVertex** m_ppVertices;      // +0x90
};

struct CVertexBufferHandle {
    unsigned char m_pad00[0xb0];
    void* m_pD3DBuffer; // +0xb0
};

struct CMeshNodeRef {
    CVertexBufferHandle* GetVertexBufferHandle(); // 0x5a2720
};

extern unsigned char* LockD3DVertexBuffer(void* pBuffer, int nOffset, int nSize, unsigned int nFlags); // 0x5c7f70
extern void UnlockD3DVertexBuffer(void* pBuffer); // 0x5c8040

struct CAurMesh {
    unsigned char m_pad00[0x8];
    CMeshNodeRef* m_pNodeRef;       // +0x08
    unsigned char m_pad0c[0x30];
    CExoArrayList<CMeshFace> m_aFaces; // +0x3c..+0x47
    unsigned char m_pad48[0x60];
    CMeshGeometryData* m_pGeomData; // +0xa8
    unsigned char m_padac[0x8];
    int m_nVertexStride;            // +0xb4
    unsigned char m_padb8[0x20];
    int m_nBaseVertexOffset;        // +0xd8
    unsigned char m_paddc[0x14];
    int m_nTangentFieldOffset;      // +0xf0

    void BuildTangentSpaceVertexBuffer();
};

void CAurMesh::BuildTangentSpaceVertexBuffer()
{
    void* pD3DBuf = m_pNodeRef->GetVertexBufferHandle()->m_pD3DBuffer;
    unsigned char* pLockedVB = LockD3DVertexBuffer(pD3DBuf, 0, 0, 0x2000);
    CVector vAxisV;
    CVector vAxisU;
    CMatrix3x3 mFaceBasis;
    CVector vTangent;
    CVector vBinormal;

    CMatrix3x3* pFaceMatrices = new CMatrix3x3[m_aFaces.m_nNum];

    int i;
    for (i = 0; i < m_aFaces.m_nNum; i++) {
        CVector vPos0 = m_pGeomData->m_ppVertices[m_aFaces[i].m_nVertIdx[0]]->m_vPos;
        CVector vPos1 = m_pGeomData->m_ppVertices[m_aFaces[i].m_nVertIdx[1]]->m_vPos;
        CVector vPos2 = m_pGeomData->m_ppVertices[m_aFaces[i].m_nVertIdx[2]]->m_vPos;

        CVector vUV0 = m_pGeomData->m_ppVertices[m_aFaces[i].m_nVertIdx[0]]->m_vTexCoord;
        CVector vUV1 = m_pGeomData->m_ppVertices[m_aFaces[i].m_nVertIdx[1]]->m_vTexCoord;
        CVector vUV2 = m_pGeomData->m_ppVertices[m_aFaces[i].m_nVertIdx[2]]->m_vTexCoord;

        CVector vEdge1 = vPos1 - vPos0;
        CVector vEdge2 = vPos2 - vPos0;

        float fDU1 = vUV1.x - vUV0.x;
        float fDU2 = vUV2.x - vUV0.x;
        float fDV1 = vUV1.y - vUV0.y;
        float fDV2 = vUV2.y - vUV0.y;

        ComputeTangentAxis(vAxisU, vEdge1, vEdge2, fDU1, fDU2);
        ComputeTangentAxis(vAxisV, vEdge1, vEdge2, fDV1, fDV2);

        vTangent = NormalizeVector(vAxisU);
        vBinormal = NormalizeVector(vAxisV);
        CVector vFaceNormal;
        vFaceNormal = CrossProduct(vTangent, vBinormal);

        CVector vVertNormal = m_pGeomData->m_ppVertices[m_aFaces[i].m_nVertIdx[0]]->m_vNormal;
        if (DotProduct(vVertNormal, vFaceNormal) < 0.0f) {
            vBinormal = -vBinormal;
            vFaceNormal = -vFaceNormal;
        }

        mFaceBasis[0] = vTangent;
        mFaceBasis[1] = vBinormal;
        mFaceBasis[2] = vFaceNormal;
        pFaceMatrices[i] = mFaceBasis;
    }

    CVector vCurVertPos;
    CVector vOtherVertPos;

    for (i = 0; i < m_aFaces.m_nNum; i++) {

        for (int j = 0; j < 3; j++) {
            vCurVertPos = m_pGeomData->m_ppVertices[m_aFaces[i].m_nVertIdx[j]]->m_vPos;

            CExoArrayList<int> aFaceIndices;
            CExoArrayList<float> aWeights(0);

            unsigned int nSmoothGroup = m_pGeomData->m_pSmoothFaces[i].m_nSmoothGroup;

            for (int k = 0; k < m_aFaces.m_nNum; k++) {
                for (int m = 0; m < 3; m++) {
                    if (k == i && m != j) {
                        continue;
                    }
                    vOtherVertPos = m_pGeomData->m_ppVertices[m_aFaces[k].m_nVertIdx[m]]->m_vPos;
                    if (VectorsEqual(vCurVertPos, vOtherVertPos)) {
                        if (k == i || (m_pGeomData->m_pSmoothFaces[k].m_nSmoothGroup & nSmoothGroup) != 0) {
                            CVector vCorner = vOtherVertPos;
                            CVector vNext = m_pGeomData->m_ppVertices[m_aFaces[k].m_nVertIdx[(m + 1) % 3]]->m_vPos;
                            CVector vPrev = m_pGeomData->m_ppVertices[m_aFaces[k].m_nVertIdx[(m + 2) % 3]]->m_vPos;

                            CVector vDir1;
                            vDir1 = NormalizeVector(vNext - vCorner);
                            CVector vDir2;
                            vDir2 = NormalizeVector(vPrev - vCorner);

                            float fDot = DotProduct(vDir2, vDir1);
                            if (fDot < -1.0f) {
                                fDot = -1.0f;
                            } else if (fDot > 1.0f) {
                                fDot = 1.0f;
                            }
                            aWeights.Add(acosf(fDot));
                            aFaceIndices.Add(k);
                            break;
                        }
                    }
                }
            }

            CMatrix3x3 mAvg(CVector(0.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, 0.0f));

            for (int n = 0; n < aFaceIndices.m_nNum; n++) {
                int nFaceIdx = aFaceIndices[n];
                float fW = aWeights[n];
                mAvg[0] += pFaceMatrices[nFaceIdx][0] * fW;
                mAvg[1] += pFaceMatrices[nFaceIdx][1] * fW;
                mAvg[2] += pFaceMatrices[nFaceIdx][2] * fW;
            }

            mAvg[0].NormalizeInPlace();
            mAvg[1].NormalizeInPlace();
            mAvg[2].NormalizeInPlace();

            mAvg = InvertMatrix3x3(mAvg);

            int nVertIdx = m_aFaces[i].m_nVertIdx[j];
            *(float*)((m_nVertexStride * nVertIdx + m_nTangentFieldOffset + m_nBaseVertexOffset) + pLockedVB + 0x00) = mAvg.m_vRow0.x;
            *(float*)((m_nVertexStride * nVertIdx + m_nTangentFieldOffset + m_nBaseVertexOffset) + pLockedVB + 0x04) = mAvg.m_vRow1.x;
            *(float*)((m_nVertexStride * nVertIdx + m_nTangentFieldOffset + m_nBaseVertexOffset) + pLockedVB + 0x08) = mAvg.m_vRow2.x;
            *(float*)((m_nVertexStride * nVertIdx + m_nTangentFieldOffset + m_nBaseVertexOffset) + pLockedVB + 0x0c) = mAvg.m_vRow0.y;
            *(float*)((m_nVertexStride * nVertIdx + m_nTangentFieldOffset + m_nBaseVertexOffset) + pLockedVB + 0x10) = mAvg.m_vRow1.y;
            *(float*)((m_nVertexStride * nVertIdx + m_nTangentFieldOffset + m_nBaseVertexOffset) + pLockedVB + 0x14) = mAvg.m_vRow2.y;
            *(float*)((m_nVertexStride * nVertIdx + m_nTangentFieldOffset + m_nBaseVertexOffset) + pLockedVB + 0x18) = mAvg.m_vRow0.z;
            *(float*)((m_nVertexStride * nVertIdx + m_nTangentFieldOffset + m_nBaseVertexOffset) + pLockedVB + 0x1c) = mAvg.m_vRow1.z;
            *(float*)((m_nVertexStride * nVertIdx + m_nTangentFieldOffset + m_nBaseVertexOffset) + pLockedVB + 0x20) = mAvg.m_vRow2.z;
        }
    }

    delete[] pFaceMatrices;
    pD3DBuf = m_pNodeRef->GetVertexBufferHandle()->m_pD3DBuffer;
    UnlockD3DVertexBuffer(pD3DBuf);
}
