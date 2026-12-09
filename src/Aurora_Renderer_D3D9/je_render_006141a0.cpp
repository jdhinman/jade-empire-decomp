// Function: je_render_006141a0
// Address:  0x006141a0 (200 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:09:31.969Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006141a0
/*
 * Notes:
 * Member function CRegionVolume::ContainsObject(CSceneObject* pObject) in the scene-region/portal visibility subsystem (0x006141a0, 200 bytes, __thiscall, 0x1c-byte local frame).
 * 
 * Role and Algorithm:
 * Tests whether a scene object's 2D world position (X, Y) lies inside any of the axis-aligned bounding regions owned by this volume.
 * 1. If pObject->m_pRenderHandle (offset 0x38) is NULL, returns false immediately.
 * 2. Initializes a local CVector3 vPos (0, 0, 0) and identity CQuaternion qRot (w=1, x=y=z=0) on the 0x1C-byte stack frame and queries pObject->GetWorldTransform(&vPos, &qRot) via virtual slot 3 (vtable offset 0x0C).
 * 3. Iterates over the m_nRegionCount (offset 0x14) entries in m_ppRegions (offset 0x10). For each SBoundRegion*, checks vPos.x >= m_fMinX (0x4C) && vPos.y >= m_fMinY (0x50) && vPos.x <= m_fMaxX (0x58) && vPos.y <= m_fMaxY (0x5C), returning true on the first containing region.
 * 4. Returns false if no region contains the object.
 * 
 * Compiler Codegen Notes:
 * Initializing CQuaternion in z, y, x, w order inside the constructor body (equivalent to chained x = y = z = 0.0f; w = 1.0f;) matches the exact descending stack initialization order [esp+0x28..0x1c] before the virtual GetWorldTransform call.
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
};

class CSceneObject {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void GetWorldTransform(CVector3* pPos, CQuaternion* pRot);

    unsigned char m_pad04[0x34];
    void* m_pRenderHandle;
};

struct SBoundRegion {
    unsigned char m_pad00[0x4c];
    float m_fMinX;
    float m_fMinY;
    unsigned char m_pad54[0x4];
    float m_fMaxX;
    float m_fMaxY;
};

class CRegionVolume {
public:
    unsigned char m_pad00[0x10];
    SBoundRegion** m_ppRegions;
    int m_nRegionCount;

    bool ContainsObject(CSceneObject* pObject);
};

bool CRegionVolume::ContainsObject(CSceneObject* pObject) {
    if (pObject->m_pRenderHandle == 0) {
        return false;
    }

    CVector3 vPos;
    CQuaternion qRot;
    pObject->GetWorldTransform(&vPos, &qRot);

    for (int i = 0; i < m_nRegionCount; ++i) {
        SBoundRegion* pRegion = m_ppRegions[i];
        if (vPos.x >= pRegion->m_fMinX && vPos.y >= pRegion->m_fMinY &&
            vPos.x <= pRegion->m_fMaxX && vPos.y <= pRegion->m_fMaxY) {
            return true;
        }
    }

    return false;
}
