// Function: je_render_005e86a0
// Address:  0x005e86a0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:15:39.305Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e86a0
/*
 * Notes:
 * Subsystem & Role:
 * `CAurRendererD3D9::SetShadowMaterialNodesFlag(bool bEnable)` (VA `0x005e86a0`, 95 bytes, `Aurora_Renderer_D3D9.cpp`, vtable slot at `.rdata` `0x0070b570`) toggles render flag bit `0x20` across all render nodes in two internal node lists whose attached material has bit 2 set in its flags byte.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CAurRendererD3D9*`. Contains an array of two 12-byte `CExoArrayList`-style node lists (`m_aNodeLists[2]`) starting at offset `+0x408` (`m_pElements` at `+0x00`, `m_nCount` at `+0x04`, `m_nAllocated` at `+0x08`; so `m_aNodeLists[0].m_nCount` sits at `+0x40c` and advances by `+0x0c` per list).
 * - `bEnable` (`[esp+4]`, `bool`): when non-zero, calls `CAurRenderNode::SetRenderFlag(0x20)` (vtable offset `+0x5c`, slot 23); when zero, calls `CAurRenderNode::ClearRenderFlag(0x20)` (vtable offset `+0x58`, slot 22).
 * - `CAurRenderNode`: holds `CAurMaterial* m_pMaterial` at offset `+0x44`.
 * - `CAurMaterial`: holds packed `bool` bitfields at offset `+0x50`; bit 2 (`(byte >> 2) & 1`, mask `0x04`) gates whether the node's flag `0x20` is updated.
 * 
 * Algorithm & Edge Cases:
 * Iterates `i = 0..1` over `m_aNodeLists[i]`, skipping empty lists (`m_nCount <= 0`). For each `j` in `0..m_nCount-1`, loads `pNode = m_aNodeLists[i].m_pElements[j]` and checks `pNode->m_pMaterial`. Nodes with a null material pointer or with bit 2 cleared are left untouched. Otherwise, the virtual flag setter or clearer is invoked with argument `0x20`.
 * 
 * Compiler Codegen Notes (MSVC 7.1 /O2 /G7):
 * - The outer loop uses `ebp` as a countdown counter from 2 (`sub ebp, 1; jne`) and advances `edi` (`&m_aNodeLists[i].m_nCount`) by `0xc`, with `add esi, 1` for the inner loop under `/G7` scheduling.
 * - Using `bool` bitfields at `+0x50` together with the conditional expression `pMat ? pMat->m_bUseShadowFlag : false` prevents MSVC 7.1 from collapsing the bit test into `test BYTE PTR [eax+0x50], 4`, reproducing the exact `mov al, BYTE PTR [eax+0x50]; shr al, 2; and al, 1; je` sequence.
 * - Both virtual dispatch branches share a hoisted `push 0x20` immediately after `test bl, bl`.
 */

#include "je_common.h"

struct CAurMaterial {
    unsigned char m_pad00[0x50];
    bool m_bFlag0 : 1;
    bool m_bFlag1 : 1;
    bool m_bUseShadowFlag : 1;
};

class CAurRenderNode {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void ClearRenderFlag(unsigned int nFlag);
    virtual void SetRenderFlag(unsigned int nFlag);

    unsigned char m_pad04[0x40];
    CAurMaterial* m_pMaterial;
};

struct CAurRenderNodeList {
    CAurRenderNode** m_pElements;
    int m_nCount;
    int m_nAllocated;
};

class CAurRendererD3D9 {
public:
    unsigned char m_pad00[0x408];
    CAurRenderNodeList m_aNodeLists[2];

    void SetShadowMaterialNodesFlag(bool bEnable);
};

void CAurRendererD3D9::SetShadowMaterialNodesFlag(bool bEnable) {
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < m_aNodeLists[i].m_nCount; ++j) {
            CAurRenderNode* pNode = m_aNodeLists[i].m_pElements[j];
            CAurMaterial* pMat = pNode->m_pMaterial;
            if (pMat ? pMat->m_bUseShadowFlag : false) {
                if (bEnable) {
                    pNode->SetRenderFlag(0x20);
                } else {
                    pNode->ClearRenderFlag(0x20);
                }
            }
        }
    }
}
