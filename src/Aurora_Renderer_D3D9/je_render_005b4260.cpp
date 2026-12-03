// Function: je_render_005b4260
// Address:  0x005b4260 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:39.473Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4260
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall C++ constructor (VA 0x005B4260, 150 bytes, 1 stack arg, ret 0x4, returns this in EAX) for a derived Aurora/Odyssey D3D9 mesh node subclass (node type 0x221, inheriting from the base mesh node constructed by je_render_005b4100). Struct layout and offsets: +0x00 uint32_t m_nNodeType (overwritten with 0x221 at the end of construction); +0x74 uint8_t m_nFlags74 (bit 4 / 0x10 cleared via &= 0xEF); +0x76 uint16_t m_wField76 (zeroed); +0x120 uint32_t m_nField120 (zeroed); +0x124..+0x12F MeshArrayA (12-byte dynamic array: element ptr at +0x0, count at +0x4, capacity at +0x8), initialized in (+0x4, +0x8, +0x0) order followed by Allocate(0) (je_render_0059a1d0); +0x130..+0x13B MeshArrayB (12-byte dynamic array, zero-initialized inline in (+0x4, +0x8, +0x0) order with no Allocate call); +0x13C..+0x147 MeshArrayC (12-byte dynamic array, zero-initialized in (+0x4, +0x8, +0x0) order followed by Allocate(0) via je_render_005a1a60). ABI/codegen rationale: Under MSVC .NET 2003 /O2 /Oy /EHsc, non-trivial destructors on BaseMeshNode and the array members trigger an fs:0x0 SEH frame with this saved at [esp+0xC]; EH state transitions to 0 after BaseMeshNode(pOwner), skips writing state 1 because MeshArrayB's inline zeroing cannot throw, and writes byte state 2 before MeshArrayC::Allocate(0). Edge cases: if either Allocate(0) throws, MSVC's EH unwind funclets destroy already-constructed subobjects in reverse order; any bit 0x10 flag set by BaseMeshNode at +0x74 is explicitly cleared for this node subtype.
 */

#include "je_common.h"

struct MeshArrayA {
    void* m_pElements;
    int32_t m_nCount;
    int32_t m_nCapacity;

    void Allocate(int32_t nSize);
    MeshArrayA() {
        m_nCount = 0;
        m_nCapacity = 0;
        m_pElements = 0;
        Allocate(0);
    }
    ~MeshArrayA();
};

struct MeshArrayB {
    void* m_pElements;
    int32_t m_nCount;
    int32_t m_nCapacity;

    MeshArrayB() {
        m_nCount = 0;
        m_nCapacity = 0;
        m_pElements = 0;
    }
    ~MeshArrayB();
};

struct MeshArrayC {
    void* m_pElements;
    int32_t m_nCount;
    int32_t m_nCapacity;

    void Allocate(int32_t nSize);
    MeshArrayC() {
        m_nCount = 0;
        m_nCapacity = 0;
        m_pElements = 0;
        Allocate(0);
    }
    ~MeshArrayC();
};

struct BaseMeshNode {
    uint32_t m_nNodeType;
    uint8_t m_pad04[0x70];
    uint8_t m_nFlags74;
    uint8_t m_pad75;
    uint16_t m_wField76;
    uint8_t m_pad78[0xA8];

    BaseMeshNode(void* pOwner);
    ~BaseMeshNode();
};

struct sub_005b4260 : public BaseMeshNode {
    uint32_t m_nField120;
    MeshArrayA m_listA;
    MeshArrayB m_listB;
    MeshArrayC m_listC;

    sub_005b4260(void* pOwner);
};

sub_005b4260::sub_005b4260(void* pOwner)
    : BaseMeshNode(pOwner)
{
    m_nFlags74 &= 0xEF;
    m_nField120 = 0;
    m_wField76 = 0;
    m_nNodeType = 0x221;
}
