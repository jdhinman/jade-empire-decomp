// Function: je_render_005ebed0
// Address:  0x005ebed0 (175 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:58:56.145Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ebed0
/*
 * Notes:
 * CAurBoundsCache::GetCachedCenter lazily computes and returns a pointer to the axis-aligned bounding-box center of the associated Aurora mesh object. Using the __thiscall convention with zero stack parameters (ret), it inspects the boolean flag m_bCenterValid at offset +0x20.
 * 
 * When m_bCenterValid is false, it default-initializes two local 3D vectors vMin and vMax to (0.0f, 0.0f, 0.0f) and calls virtual m_pMesh->GetBoundingBox(&vMin, &vMax) (m_pMesh at offset +0x10, vtable offset +0x168). It then computes the midpoint (vMax + vMin) / 2.0f using inline vector addition and the external Vector operator/(const Vector&, float), stores the result into m_vCenter at offset +0x14, and sets m_bCenterValid to true. Finally, it returns &m_vCenter in eax.
 * 
 * Under MSVC 7.1 /O2, declaring operator/(const Vector&, float) directly as an extern function rather than through an inline wrapper causes the compiler to copy the returned 12-byte Vector directly from [eax], [eax+4], [eax+8] into m_vCenter, matching all 46 instructions across 175 bytes.
 */

#define VPAD4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#define VPAD16(p) VPAD4(p##a) VPAD4(p##b) VPAD4(p##c) VPAD4(p##d)

struct Vector {
    float x;
    float y;
    float z;

    Vector() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline Vector operator+(const Vector& a, const Vector& b) {
    return Vector(a.x + b.x, a.y + b.y, a.z + b.z);
}

extern Vector __cdecl operator/(const Vector& v, float fDivisor);

class CAurMeshObject {
public:
    VPAD16(v0) VPAD16(v1) VPAD16(v2) VPAD16(v3)
    VPAD16(v4)
    VPAD4(v5) VPAD4(v6)
    virtual void VFunc160();
    virtual void VFunc164();
    virtual void GetBoundingBox(Vector* pOutMin, Vector* pOutMax);
};

class CAurBoundsCache {
public:
    unsigned char m_pad00[0x10];
    CAurMeshObject* m_pMesh;
    Vector m_vCenter;
    bool m_bCenterValid;

    Vector* GetCachedCenter();
};

Vector* CAurBoundsCache::GetCachedCenter() {
    if (!m_bCenterValid) {
        Vector vMin;
        Vector vMax;
        m_pMesh->GetBoundingBox(&vMin, &vMax);
        m_vCenter = (vMax + vMin) / 2.0f;
        m_bCenterValid = true;
    }
    return &m_vCenter;
}
