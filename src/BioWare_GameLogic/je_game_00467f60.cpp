// Function: je_game_00467f60
// Address:  0x00467f60 (352 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:26:34.159Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00467f60
/*
 * Notes:
 * CWalkmeshRoomBounds::RecomputeWorldBounds (0x00467f60, 352 B, BioWare_GameLogic.cpp) recalculates the world-space axis-aligned bounding box (m_vWorldMin and m_vWorldMax) for a walkmesh room by sweeping all vertices of its attached CWalkmeshGeometry and transforming the local min/max corners into world coordinates.
 * 
 * Class layout & fields:
 * - CWalkmeshRoomBounds: void* m_pLastSource (+0x30), CWalkmeshGeometry* m_pMesh (+0x34), void* m_pCurrentSource (+0x44), SVector3 m_vWorldMin (+0x48), and SVector3 m_vWorldMax (+0x54).
 * - CWalkmeshGeometry: virtual GetVertex(int nIndex, SVector3* pOutVert) at vtable +0x2C (slot 11), virtual int GetVertexCount() at vtable +0x30 (slot 12), and virtual SVector3 TransformToWorld(const SVector3&) at vtable +0x7C (slot 31).
 * - External helpers: VectorMin (0x005c03c0) and VectorMax (0x005c0420) returning component-wise SVector3 bounds by value.
 * 
 * Algorithm & side effects:
 * 1. Early-exits if m_pCurrentSource is null or unchanged relative to m_pLastSource.
 * 2. Queries nCount = m_pMesh->GetVertexCount(); if nCount > 0, initializes vVert, vMin, and vMax to (0, 0, 0), fetches vertex 0 into vMin, and copies vMin to vMax.
 * 3. Loops i from 1 to nCount - 1, fetching vertex i into vVert and folding vMin = VectorMin(vMin, vVert) and vMax = VectorMax(vMax, vVert).
 * 4. Transforms local vMin and vMax via pMesh->TransformToWorld into m_vWorldMin (+0x48) and m_vWorldMax (+0x54).
 * 
 * Compiler codegen details:
 * - Declaring vVert, vMin, and vMax with explicit (0.0f, 0.0f, 0.0f) constructors inside the if (nCount > 0) block schedules GetVertex(0) argument setup ahead of the nine zero stores and matches all 112/112 instructions and 0x3C stack layout on MSVC 7.1 /O2.
 */

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() {}
    SVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

extern "C" SVector3 VectorMin(const SVector3& a, const SVector3& b);
extern "C" SVector3 VectorMax(const SVector3& a, const SVector3& b);

class CWalkmeshGeometry {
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
    virtual void GetVertex(int nIndex, SVector3* pOutVert); // +0x2C (slot 11)
    virtual int GetVertexCount();                           // +0x30 (slot 12)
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
    virtual SVector3 TransformToWorld(const SVector3& vLocal); // +0x7C (slot 31)
};

class CWalkmeshRoomBounds {
public:
    uint32_t m_pad00[0x30 / 4];
    void* m_pLastSource;          // +0x30
    CWalkmeshGeometry* m_pMesh;   // +0x34
    uint32_t m_pad38[3];
    void* m_pCurrentSource;       // +0x44
    SVector3 m_vWorldMin;         // +0x48
    SVector3 m_vWorldMax;         // +0x54

    void RecomputeWorldBounds();
};

void CWalkmeshRoomBounds::RecomputeWorldBounds()
{
    if (m_pCurrentSource == 0 || m_pCurrentSource == m_pLastSource) {
        return;
    }

    CWalkmeshGeometry* pMesh = m_pMesh;
    int nCount = pMesh->GetVertexCount();
    if (nCount > 0) {
        SVector3 vVert(0.0f, 0.0f, 0.0f);
        SVector3 vMin(0.0f, 0.0f, 0.0f);
        SVector3 vMax(0.0f, 0.0f, 0.0f);

        pMesh->GetVertex(0, &vMin);
        vMax = vMin;

        for (int i = 1; i < nCount; ++i) {
            pMesh->GetVertex(i, &vVert);
            vMin = VectorMin(vMin, vVert);
            vMax = VectorMax(vMax, vVert);
        }

        m_vWorldMin = pMesh->TransformToWorld(vMin);
        m_vWorldMax = pMesh->TransformToWorld(vMax);
    }
}
