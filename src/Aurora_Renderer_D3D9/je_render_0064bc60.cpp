// Function: je_render_0064bc60
// Address:  0x0064bc60 (278 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:04:22.864Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064bc60
/*
 * Notes:
 * ### Overview
 * `sub_0064bc60` (`CRenderMeshData::~CRenderMeshData`) is the virtual destructor of a D3D9 Aurora renderer geometry/mesh data container (invoked from `sub_005ef710`). It destroys two embedded `0x1C`-byte renderer subobjects and frees nine contiguous `0x0C`-byte dynamic arrays (`CExoArrayList` layout) in reverse declaration order under C++ exception handling.
 * 
 * ### Class Layout
 * - `0x00`: vtable pointer (restored at destructor entry).
 * - `0x0C, 0x18, 0x24, 0x30, 0x3C, 0x48, 0x54, 0x60, 0x6C`: Nine `0x0C`-byte `CExoArrayList<T>` buffers (vertex/index/attribute streams), each freeing its heap pointer via `operator delete` (`sub_006b2306`) if non-null.
 * - `0x88`, `0xA4`: Two `0x1C`-byte renderer subobjects destroyed via `sub_005b4e30` (`trylevel 8` and `9`).
 * 
 * ### Modding Notes
 * - All nine array buffers are freed with plain `operator delete` without per-element destructors, confirming they store POD/numeric mesh data (positions, normals, UVs, skin weights, or triangle indices).
 */

#include "je_common.h"

struct CArray0C {
    int32_t* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    ~CArray0C() {
        if (m_pData) {
            delete[] m_pData;
        }
    }
};

struct CSub1C {
    uint8_t m_data[0x1c];
    ~CSub1C();
};

class CRenderMeshData {
public:
    int32_t m_n04;
    int32_t m_n08;
    CArray0C m_a0C;
    CArray0C m_a18;
    CArray0C m_a24;
    CArray0C m_a30;
    CArray0C m_a3C;
    CArray0C m_a48;
    CArray0C m_a54;
    CArray0C m_a60;
    CArray0C m_a6C;
    uint8_t m_pad78[0x10];
    CSub1C m_s88;
    CSub1C m_sA4;

    virtual ~CRenderMeshData();
};

CRenderMeshData::~CRenderMeshData() {
}
