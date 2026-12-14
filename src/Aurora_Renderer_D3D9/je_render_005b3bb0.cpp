// Function: je_render_005b3bb0
// Address:  0x005b3bb0 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:24:45.465Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b3bb0
/*
 * Notes:
 * CAuroraGeometryNode::CAuroraGeometryNode (0x005b3bb0, 52 bytes, Aurora_Renderer_D3D9.cpp) is a __thiscall constructor for a derived Aurora scene/model node class (node type bitmask `0xa001`) that initializes its base node header, two embedded dynamic array members, and two state flags.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): newly allocated `CAuroraGeometryNode` instance (returned in EAX per MSVC __thiscall constructor ABI).
 * - `pParent` (`[esp+0x4]`): pointer passed through to the base `CAuroraNodeHeader(void*)` constructor (`0x005a2740`).
 * - `+0x00`: `uint32_t m_nNodeType` — overwritten with `0xa001` after base construction.
 * - `+0x3c..+0x47`: `CAuroraArray m_aList3C` (`m_pData`, `m_nCount`, `m_nCapacity`, all zero-initialized by inline default constructor).
 * - `+0x50`: `uint8_t m_bFlag50` (initialized to `0`).
 * - `+0x51`: `uint8_t m_bFlag51` (initialized to `1`).
 * - `+0x54..+0x5f`: `CAuroraArray m_aList54` (`m_pData`, `m_nCount`, `m_nCapacity`, all zero-initialized by inline default constructor).
 * 
 * Algorithm & Compiler Codegen:
 * - Saves `this` in `esi`, forwards `pParent` to the base constructor `0x005a2740`, then zeroes `eax` once (`xor eax, eax`) to initialize both `CAuroraArray` triples and `m_bFlag50`.
 * - Under MSVC .NET 2003 (`/O2 /Oy`), modeling `+0x3c..+0x44` and `+0x54..+0x5c` as `CAuroraArray` subobjects with inline default constructors places `mov BYTE PTR [esi+0x51], 0x1` strictly between `+0x50` and `+0x54`, matching the binary's exact store schedule instead of sinking the immediate byte store after `+0x5c`.
 */

#include "je_common.h"

struct CAuroraArray {
    void* m_pData;
    uint32_t m_nCount;
    uint32_t m_nCapacity;
    CAuroraArray() : m_pData(0), m_nCount(0), m_nCapacity(0) {}
};

class CAuroraNodeHeader {
public:
    uint32_t m_nNodeType;
    unsigned char m_pad04[0x38];
    CAuroraNodeHeader(void* pParent);
};

class CAuroraGeometryNode : public CAuroraNodeHeader {
public:
    CAuroraArray m_aList3C;
    unsigned char m_pad48[0x8];
    uint8_t m_bFlag50;
    uint8_t m_bFlag51;
    unsigned char m_pad52[0x2];
    CAuroraArray m_aList54;

    CAuroraGeometryNode(void* pParent);
};

CAuroraGeometryNode::CAuroraGeometryNode(void* pParent)
    : CAuroraNodeHeader(pParent),
      m_bFlag50(0),
      m_bFlag51(1)
{
    m_nNodeType = 0xa001;
}
