// Function: je_render_00403530
// Address:  0x00403530 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:28.870Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403530
/*
 * Notes:
 * Purpose: Retrieves the 3D vector at m_pData[index], passes it through the virtual transform/query method at vtable+0x7c (slot 31), and writes the resulting coordinates to *outX, *outY, and *outZ. Struct offsets on CAuroraRendererD3D9: +0x00 vtable pointer (virtual slot 31 at +0x7c: virtual void vf31(Vector3& out, const Vector3& in) with __thiscall callee cleanup), +0xa0 int32_t m_nCount, +0xa4 Vector3* m_pData (12-byte stride computed via index*3*4). ABI/codegen rationale: __thiscall passes this in ECX and cleans 16 bytes of stack args (ret 0x10). MSVC 2003 reserves the 12-byte local Vector3 at entry (sub esp, 0xc), short-circuits on m_pData == NULL and signed index >= m_nCount (jge), invokes [esi+0x7c] with ECX intact, and stores v.x/v.y/v.z via x87 fld/fstp with interleaved pointer loads and pop esi before v.z. Edge cases: returns early leaving output pointers untouched if m_pData is NULL or index >= m_nCount; negative index values are not checked against 0, and output pointers are dereferenced unconditionally when the bounds check succeeds.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void vf3() {}
    virtual void vf4() {}
    virtual void vf5() {}
    virtual void vf6() {}
    virtual void vf7() {}
    virtual void vf8() {}
    virtual void vf9() {}
    virtual void vf10() {}
    virtual void vf11() {}
    virtual void vf12() {}
    virtual void vf13() {}
    virtual void vf14() {}
    virtual void vf15() {}
    virtual void vf16() {}
    virtual void vf17() {}
    virtual void vf18() {}
    virtual void vf19() {}
    virtual void vf20() {}
    virtual void vf21() {}
    virtual void vf22() {}
    virtual void vf23() {}
    virtual void vf24() {}
    virtual void vf25() {}
    virtual void vf26() {}
    virtual void vf27() {}
    virtual void vf28() {}
    virtual void vf29() {}
    virtual void vf30() {}
    virtual void vf31(Vector3& out, const Vector3& in) = 0;

    uint8_t m_pad[0x9c];
    int32_t m_nCount;
    Vector3* m_pData;

    void sub_00403530(int32_t index, float* outX, float* outY, float* outZ);
};

void CAuroraRendererD3D9::sub_00403530(int32_t index, float* outX, float* outY, float* outZ) {
    if (m_pData && index < m_nCount) {
        Vector3 v;
        vf31(v, m_pData[index]);
        *outX = v.x;
        *outY = v.y;
        *outZ = v.z;
    }
}
