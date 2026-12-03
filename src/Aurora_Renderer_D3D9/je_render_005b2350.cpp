// Function: je_render_005b2350
// Address:  0x005b2350 (542 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:04:24.353Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b2350
/*
 * Notes:
 * Constructor for a derived D3D9 mesh/cloth/deformable render-node object (size 0xc4, in Aurora_Renderer_D3D9.cpp) constructed from a source mesh descriptor pointer (arg0). Calls the 0x80-byte polymorphic base class constructor (je_render_005ac700) passing arg0, installs the derived vftable at +0x00, and initializes two 12-byte Aurora dynamic array members (data/count/capacity) at +0x8c (which immediately calls je_render_005a2460(0)) and +0x98, plus a zero-initialized Vec3 at +0xa4..+0xac. Under MSVC .NET 2003 /EHsc, base construction establishes EH state 0 and the two unwinding array members advance EH state to 2 (eliding the dead store of state 1 between non-throwing inline member stores). The constructor reads signed 16-bit vertex count at arg0+0xec and allocates three Vec3 arrays via new Vec3[numVerts] stored at +0x80, +0x84, and +0x88; because Vec3 has an inline zeroing default constructor and trivial destructor, MSVC emits inlined post-new initialization loops without array cookies. If numVerts > 0, it copies source vertex positions from *(Vec3**)(arg0+0x190) into both +0x80 and +0x88 while filling +0x84 with (0.0f, 0.0f, 1.0f) (default +Z normal/up vector). Finally, it calls arg0->je_render_005a2d40(&this->m_b8, &this->m_bc), clears +0xc0 to 0, sets the dirty/ready byte flag at +0xb4 to 1, and returns this. Edge cases: when numVerts <= 0, the copy loop is skipped and the inlined new[] constructor loops skip element initialization; if operator new[] returns null, the null check branches cleanly before writing the pointer.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float vx, float vy, float vz) : x(vx), y(vy), z(vz) {}
};

struct MeshSource {
    uint8_t pad00[0xec];
    int16_t numVerts;
    uint8_t padEE[0x190 - 0xee];
    Vec3* verts;
    void GetBounds(int32_t* outA, int32_t* outB);
};

struct BaseNode {
    uint8_t pad04[0x7c];
    BaseNode(MeshSource* src);
    virtual ~BaseNode();
};

struct ArrayWithAlloc {
    void* data;
    int32_t count;
    int32_t capacity;
    ArrayWithAlloc() {
        count = 0;
        capacity = 0;
        data = 0;
        Allocate(0);
    }
    ~ArrayWithAlloc();
    void Allocate(int32_t n);
};

struct ArrayPlain {
    void* data;
    int32_t count;
    int32_t capacity;
    ArrayPlain() {
        count = 0;
        capacity = 0;
        data = 0;
    }
    ~ArrayPlain();
};

class sub_005b2350 : public BaseNode {
public:
    Vec3* m_verts0;
    Vec3* m_verts1;
    Vec3* m_verts2;
    ArrayWithAlloc m_arr1;
    ArrayPlain m_arr2;
    Vec3 m_a4;
    int32_t m_b0;
    uint8_t m_b4;
    uint8_t padB5[3];
    int32_t m_b8;
    int32_t m_bc;
    int32_t m_c0;

    sub_005b2350(MeshSource* src);
    virtual ~sub_005b2350();
};

sub_005b2350::sub_005b2350(MeshSource* src)
    : BaseNode(src)
    , m_arr1()
    , m_arr2()
    , m_a4()
{
    m_verts0 = new Vec3[src->numVerts];
    m_verts1 = new Vec3[src->numVerts];
    m_verts2 = new Vec3[src->numVerts];
    for (int i = 0; i < src->numVerts; ++i) {
        m_verts0[i] = src->verts[i];
        m_verts1[i] = Vec3(0.0f, 0.0f, 1.0f);
        m_verts2[i] = src->verts[i];
    }
    src->GetBounds(&m_b8, &m_bc);
    m_c0 = 0;
    m_b4 = 1;
}
