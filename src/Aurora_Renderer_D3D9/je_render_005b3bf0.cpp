// Function: je_render_005b3bf0
// Address:  0x005b3bf0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:33:52.911Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b3bf0
/*
 * Notes:
 * CAuroraSkinNode::CAuroraSkinNode (0x005b3bf0) constructs a derived Aurora model node with type mask 0x22001 (base geometry node 0x2001 plus skin/derived flag 0x20000), initializing its base node, geometry array, visibility flags, and two derived dynamic arrays.
 * 
 * Subsystem & Inheritance Hierarchy:
 * Part of the Aurora D3D9 model node hierarchy (called from 0x005bdf90, adjacent to sibling node constructors at 0x005b3b80 for 0x6001 and 0x005b3bb0 for 0xa001):
 * - CAuroraModelNodeBase (0x3C bytes, ctor at 0x005a2740): +0x00 m_nNodeTypeFlags
 * - CAuroraGeometryNode (+0x3C..+0x53, type 0x2001): +0x3C m_aGeometryData (12-byte CExoArrayHeader), +0x50 m_bDisabled (0), +0x51 m_bVisible (1)
 * - CAuroraSkinNode (+0x54..+0x6B, type 0x22001): +0x54 m_aBoneWeights (12-byte CExoArrayHeader), +0x60 m_aBoneIndices (12-byte CExoArrayHeader)
 * 
 * Parameters & Return:
 * - this (ECX): CAuroraSkinNode* uninitialized object storage
 * - szNodeName ([esp+0x4], __thiscall, ret 0x4): node name/identifier forwarded to base constructor 0x005a2740
 * - Returns this (EAX).
 * 
 * Codegen Notes:
 * Inlining CAuroraGeometryNode's constructor and the three CExoArrayHeader default constructors causes MSVC 7.1 (/O2) to emit a single xor eax, eax and initialize all fields in ascending offset order, keeping mov BYTE PTR [esi+0x51], 1 directly between [esi+0x50] and [esi+0x54] while eliminating the dead 0x2001 store in favor of the final 0x22001 write to [esi].
 */

#include "je_common.h"

struct CExoArrayHeader {
    void* m_pElements;
    int32_t m_nNumElements;
    int32_t m_nArraySize;

    CExoArrayHeader() : m_pElements(0), m_nNumElements(0), m_nArraySize(0) {}
};

class CAuroraModelNodeBase {
public:
    uint32_t m_nNodeTypeFlags;
    uint8_t m_pad04[0x38];

    CAuroraModelNodeBase(const char* szNodeName);
};

class CAuroraGeometryNode : public CAuroraModelNodeBase {
public:
    CExoArrayHeader m_aGeometryData;
    uint8_t m_pad48[0x8];
    uint8_t m_bDisabled;
    uint8_t m_bVisible;
    uint8_t m_pad52[0x2];

    CAuroraGeometryNode(const char* szNodeName)
        : CAuroraModelNodeBase(szNodeName) {
        m_nNodeTypeFlags = 0x2001;
        m_bDisabled = 0;
        m_bVisible = 1;
    }
};

class CAuroraSkinNode : public CAuroraGeometryNode {
public:
    CExoArrayHeader m_aBoneWeights;
    CExoArrayHeader m_aBoneIndices;

    CAuroraSkinNode(const char* szNodeName);
};

CAuroraSkinNode::CAuroraSkinNode(const char* szNodeName)
    : CAuroraGeometryNode(szNodeName) {
    m_nNodeTypeFlags = 0x22001;
}
