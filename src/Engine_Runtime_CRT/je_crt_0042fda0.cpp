// Function: je_crt_0042fda0
// Address:  0x0042fda0 (110 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:49:47.298Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042fda0
/*
 * Notes:
 * CTransformVolume::TransformSegment clips a 3D line segment against the volume and, if the segment intersects, transforms both endpoints into the volume's coordinate space in place.
 * 
 * Parameters: CVector3* pStart (first 12-byte endpoint pointer at [esp+0x14]) and CVector3* pEnd (second 12-byte endpoint pointer at [esp+0x20]; ret 8, returns 1 on intersection or 0 otherwise).
 * 
 * Key virtual methods: CTransformVolume::ClipSegment(CVector3*, CVector3*) at vtable +0x14, and CTransformVolume::TransformPoint(CVector3*) at vtable +0x7C returning a 12-byte CVector3 by value via hidden sret pointer.
 * 
 * Algorithm: Invokes ClipSegment(pStart, pEnd); if it returns 0, immediately returns 0 without modifying the endpoints. Otherwise computes *pStart = TransformPoint(pStart) and *pEnd = TransformPoint(pEnd), then returns 1.
 * 
 * Compiler codegen details: MSVC 7.1 allocates a single 12-byte (0xC) stack temporary reused as the hidden sret buffer for both TransformPoint calls, copying all three float dwords out of [eax+0/+4/+8] into *pStart and *pEnd via ecx/edx/eax.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

class CTransformVolume {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual int ClipSegment(CVector3* pStart, CVector3* pEnd);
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
    virtual CVector3 TransformPoint(CVector3* pPoint);

    int TransformSegment(CVector3* pStart, CVector3* pEnd);
};

int CTransformVolume::TransformSegment(CVector3* pStart, CVector3* pEnd) {
    if (ClipSegment(pStart, pEnd)) {
        *pStart = TransformPoint(pStart);
        *pEnd = TransformPoint(pEnd);
        return 1;
    }
    return 0;
}
