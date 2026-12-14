// Function: je_render_005b3b80
// Address:  0x005b3b80 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:04:02.130Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b3b80
/*
 * Notes:
 * Role & Subsystem:
 * CAurRenderNode::CAurRenderNode (Aurora_Renderer_D3D9.cpp) constructs a specialized Aurora scene-graph/model node (node type tag 0x6001) by invoking the base CAurNodeBase constructor and initializing its derived geometry fields and state flags.
 * 
 * Parameters & Struct Layout:
 * Uses __thiscall with the newly allocated node in ECX and one 32-bit stack parameter (void* pModelHeader at [esp+0x4], callee-cleaned via ret 0x4). Key fields:
 * - +0x00 (uint32_t m_nNodeType): Aurora node type bitmask/tag, set to 0x6001.
 * - +0x3C (uint32_t m_nVertexCount): zero-initialized.
 * - +0x40 (uint32_t m_nIndexCount): zero-initialized.
 * - +0x44 (void* m_pGeometryData): zero-initialized.
 * - +0x50 (uint8_t m_bInitialized): cleared to 0.
 * - +0x51 (uint8_t m_bVisible): set to 1.
 * 
 * Algorithm & Side Effects:
 * Delegates initial setup to CAurNodeBase::CAurNodeBase (0x005A2740) with pModelHeader, clears the derived 32-bit fields (+0x3C, +0x40, +0x44) and byte flag (+0x50), sets +0x51 to 1, overwrites m_nNodeType (+0x00) with 0x6001, and returns `this` in EAX.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, `this` is preserved in ESI across the base constructor call, a single `xor eax, eax` supplies the zero value for all four zeroed fields (three 32-bit stores and one 8-bit `al` store), followed by immediate stores for +0x51 (1) and +0x00 (0x6001) in 43 bytes.
 */

#include "je_common.h"

class CAurNodeBase {
public:
    uint32_t m_nNodeType;
    unsigned char m_pad04[0x38];

    CAurNodeBase(void* pModelHeader);
};

class CAurRenderNode : public CAurNodeBase {
public:
    uint32_t m_nVertexCount;
    uint32_t m_nIndexCount;
    void* m_pGeometryData;
    unsigned char m_pad48[0x08];
    uint8_t m_bInitialized;
    uint8_t m_bVisible;

    CAurRenderNode(void* pModelHeader);
};

CAurRenderNode::CAurRenderNode(void* pModelHeader)
    : CAurNodeBase(pModelHeader) {
    m_nVertexCount = 0;
    m_nIndexCount = 0;
    m_pGeometryData = 0;
    m_bInitialized = 0;
    m_bVisible = 1;
    m_nNodeType = 0x6001;
}
