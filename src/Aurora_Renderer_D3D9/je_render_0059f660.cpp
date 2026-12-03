// Function: je_render_0059f660
// Address:  0x0059f660 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:02:23.296Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059f660
/*
 * Notes:
 * Resets an Aurora D3D9 renderable object's world-space culling AABB (+0x1A8 min, +0x1B4 max) to an inverted empty sentinel box (+10000.0f to -10000.0f on all three axes) and immediately notifies m_pSpatialIndex->UpdateBounds() (vtable +0xAC) with the object's spatial proxy handle (+0x238). Modders streaming custom large-scale exterior geometry beyond +/-10000 world units should note this default uninitialized AABB sentinel magnitude.
 */

#include "je_common.h"

struct AuroraSpatialIndex {
    virtual void vfn0();  virtual void vfn1();  virtual void vfn2();  virtual void vfn3();
    virtual void vfn4();  virtual void vfn5();  virtual void vfn6();  virtual void vfn7();
    virtual void vfn8();  virtual void vfn9();  virtual void vfn10(); virtual void vfn11();
    virtual void vfn12(); virtual void vfn13(); virtual void vfn14(); virtual void vfn15();
    virtual void vfn16(); virtual void vfn17(); virtual void vfn18(); virtual void vfn19();
    virtual void vfn20(); virtual void vfn21(); virtual void vfn22(); virtual void vfn23();
    virtual void vfn24(); virtual void vfn25(); virtual void vfn26(); virtual void vfn27();
    virtual void vfn28(); virtual void vfn29(); virtual void vfn30(); virtual void vfn31();
    virtual void vfn32(); virtual void vfn33(); virtual void vfn34(); virtual void vfn35();
    virtual void vfn36(); virtual void vfn37(); virtual void vfn38(); virtual void vfn39();
    virtual void vfn40(); virtual void vfn41(); virtual void vfn42();
    virtual void UpdateBounds(const Vector3* boundsMin, const Vector3* boundsMax, uint32_t proxyHandle);
};

struct Vector3Ctor {
    float x, y, z;
    Vector3Ctor() {}
    Vector3Ctor(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct AuroraCullableObject {
    uint8_t pad00[0x6C];
    AuroraSpatialIndex* spatialIndex;
    uint8_t pad70[0x138];
    Vector3Ctor boundsMin;
    Vector3Ctor boundsMax;
    uint8_t pad1C0[0x78];
    uint32_t proxyHandle;

    void sub_0059f660();
};

void AuroraCullableObject::sub_0059f660() {
    boundsMin = Vector3Ctor(10000.0f, 10000.0f, 10000.0f);
    boundsMax = Vector3Ctor(-10000.0f, -10000.0f, -10000.0f);
    spatialIndex->UpdateBounds((const Vector3*)&boundsMin, (const Vector3*)&boundsMax, proxyHandle);
}
