// Function: je_render_00646710
// Address:  0x00646710 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:07:00.398Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00646710
/*
 * Notes:
 * Function Role & Subsystem:
 * CRenderResourceMap::CRenderResourceMap (Aurora_Renderer_D3D9.cpp) is the default constructor for an MSVC 7.1 STL red-black tree associative container (`std::_Tree`-based map with 8-byte key/value payload) used by the Direct3D 9 renderer subsystem.
 * 
 * Calling Convention & Layout:
 * Standard __thiscall constructor taking `this` in ECX, zero stack arguments, and returning `this` in EAX.
 * Container layout:
 * - +0x00 (uint32_t m_nComparatorPad): allocator/comparator base subobject storage.
 * - +0x04 (CRenderTreeNode* m_pHead): sentinel head node pointer.
 * - +0x08 (uint32_t m_nSize): element count initialized to 0.
 * 24-byte red-black tree node layout (CRenderTreeNode):
 * - +0x00 m_pLeft, +0x04 m_pParent, +0x08 m_pRight, +0x0C..+0x13 key/value pair, +0x14 m_nColor, +0x15 m_bIsNil.
 * 
 * Algorithm, Side Effects & Invariants:
 * Allocates a 24-byte sentinel node via AllocateSentinelNode(), stores it in m_pHead, marks m_bIsNil = 1, links m_pParent, m_pLeft, and m_pRight to m_pHead itself (representing an empty tree), and sets m_nSize = 0.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) saves `this` in ESI, reuses ECX directly for the sentinel allocation call, and reloads `eax = [esi+0x4]` after each pointer/byte store through `m_pHead` due to conservative pointer-aliasing rules before returning `this` in EAX.
 */

struct CRenderTreeNode {
    CRenderTreeNode* m_pLeft;
    CRenderTreeNode* m_pParent;
    CRenderTreeNode* m_pRight;
    uint32_t m_nKey;
    uint32_t m_nValue;
    uint8_t m_nColor;
    uint8_t m_bIsNil;
    uint8_t m_pad16[2];
};

class CRenderResourceMap {
public:
    uint32_t m_nComparatorPad;
    CRenderTreeNode* m_pHead;
    uint32_t m_nSize;

    CRenderTreeNode* AllocateSentinelNode();
    CRenderResourceMap();
};

CRenderResourceMap::CRenderResourceMap() {
    m_pHead = AllocateSentinelNode();
    m_pHead->m_bIsNil = 1;
    m_pHead->m_pParent = m_pHead;
    m_pHead->m_pLeft = m_pHead;
    m_pHead->m_pRight = m_pHead;
    m_nSize = 0;
}
