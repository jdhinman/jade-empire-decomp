// Function: je_game_00469240
// Address:  0x00469240 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:07:57.046Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00469240
/*
 * Notes:
 * CSWAreaWalkMesh::CSWAreaWalkMesh() is the constructor for the derived area walkmesh collision object in the BioWare Aurora/Odyssey engine game logic subsystem. It inherits from CWalkMesh, passing the Aurora resource type identifiers 0x7d2 (2002, binary model .mdl) and 0x7e0 (2016, area walkmesh .wok) to the base constructor CWalkMesh::CWalkMesh(uint16_t, uint16_t). The base constructor initializes the embedded CResRef at +0x0c, transform/bounding vectors, an identity quaternion at +0x38..+0x44, internal vertex/face array lists at +0x74..+0x88, and defaults the five surface-flag fields at +0x8c..+0x9c to 0xf.
 * 
 * After base construction completes, this constructor installs the CSWAreaWalkMesh vtable pointer at +0x00 and overrides the five 32-bit surface/collision bitmask fields inherited from CWalkMesh:
 * - +0x90 (m_nWalkableMask) = 0x1
 * - +0x9c (m_nLineOfSightMask) = 0x2
 * - +0x8c (m_nNonWalkableMask) = 0x4
 * - +0x94 (m_nObscuringMask) = 0x8
 * - +0x98 (m_nAllSurfacesMask) = 0xf (union of all four surface flag bits)
 * 
 * The function uses the __thiscall convention (this pointer in ECX, returned in EAX) with no stack parameters. Because CSWAreaWalkMesh introduces no member objects with non-trivial destructors, MSVC 7.1 omits any SEH frame under /EHsc, saves only ESI for the this pointer, pushes both 16-bit resource type constants as 32-bit stack arguments prior to the base constructor call, emits the five immediate DWORD stores in exact source assignment order, and returns the constructed instance pointer in EAX.
 */

#include "je_common.h"

class CWalkMesh {
public:
    CWalkMesh(uint16_t nModelResType, uint16_t nWalkmeshResType);
    virtual ~CWalkMesh();

    uint8_t m_pad04[0x88];
    uint32_t m_nNonWalkableMask;  // 0x8c
    uint32_t m_nWalkableMask;     // 0x90
    uint32_t m_nObscuringMask;    // 0x94
    uint32_t m_nAllSurfacesMask;  // 0x98
    uint32_t m_nLineOfSightMask;  // 0x9c
};

class CSWAreaWalkMesh : public CWalkMesh {
public:
    CSWAreaWalkMesh();
    virtual ~CSWAreaWalkMesh();
};

CSWAreaWalkMesh::CSWAreaWalkMesh()
    : CWalkMesh(0x7d2, 0x7e0)
{
    m_nWalkableMask = 0x1;
    m_nLineOfSightMask = 0x2;
    m_nNonWalkableMask = 0x4;
    m_nObscuringMask = 0x8;
    m_nAllSurfacesMask = 0xf;
}
