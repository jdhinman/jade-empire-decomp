// Function: je_render_00403b00
// Address:  0x00403b00 (178 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:10:20.291Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403b00
/*
 * Notes:
 * CAuroraBoundable::GetBoundingBoxCenter (0x00403b00, Aurora_Renderer_D3D9.cpp) computes the geometric midpoint of an object's axis-aligned bounding box by querying its virtual bounding-box extents.
 * 
 * Parameters and Calling Convention:
 * - __thiscall on CAuroraBoundable* (ECX); takes one stack parameter pOutCenter (CExoVector3*, ret 0x4) and returns the int status code from GetBoundingBox in EAX.
 * 
 * Algorithm and Side Effects:
 * 1. Default-constructs two stack-allocated 3D vectors vMin and vMax (zeroing all 6 floats across a 0x18-byte frameless stack area).
 * 2. Calls virtual GetBoundingBox(&vMin, &vMax) at vtable +0x14 (slot 5).
 * 3. If GetBoundingBox succeeds (returns non-zero), computes *pOutCenter = (vMax + vMin) * 0.5f using inlined CExoVector3 operator+ and scalar operator* (multiplying each component by 0.5f from 0x006e1914).
 * 4. If GetBoundingBox fails (returns 0), zeroes pOutCenter->x, y, and z directly to 0.0f.
 * 5. Returns the integer status code from GetBoundingBox unchanged in EAX.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) schedules the 6 zero-stores of vMin/vMax after pushing their addresses, evaluates the 3 component sums on the x87 FPU stack before multiplying each by 0.5f and spilling through the temporary return slot, and hoists xor edx, edx to reuse 0 for both the cmp eax, edx check and the 3-dword zero-fill in the failure branch.
 */

#include "je_common.h"

struct CExoVector3 {
    float x, y, z;

    CExoVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    CExoVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CExoVector3 operator+(const CExoVector3& rhs) const {
        return CExoVector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    CExoVector3 operator*(float s) const {
        return CExoVector3(x * s, y * s, z * s);
    }
};

class CAuroraBoundable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int GetBoundingBox(CExoVector3* pMin, CExoVector3* pMax);

    int GetBoundingBoxCenter(CExoVector3* pOutCenter);
};

int CAuroraBoundable::GetBoundingBoxCenter(CExoVector3* pOutCenter) {
    CExoVector3 vMin;
    CExoVector3 vMax;
    int nResult = GetBoundingBox(&vMin, &vMax);
    if (nResult != 0) {
        *pOutCenter = (vMax + vMin) * 0.5f;
    } else {
        pOutCenter->x = 0.0f;
        pOutCenter->y = 0.0f;
        pOutCenter->z = 0.0f;
    }
    return nResult;
}
