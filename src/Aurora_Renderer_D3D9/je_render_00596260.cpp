// Function: je_render_00596260
// Address:  0x00596260 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:52:19.994Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00596260
/*
 * Notes:
 * CD3DSurfaceCache::FindSurface (VA 0x00596260, 64 bytes) is a __thiscall D3D9 renderer cache lookup method in Aurora_Renderer_D3D9.cpp that searches a singly-linked list of cached surface/resource nodes for an entry matching four 32-bit descriptor fields. It is called from renderer and runtime callers at 0x0054DB10 and 0x00597680.
 * 
 * Struct layout and parameters: `this` (ECX) holds `SD3DSurfaceNode* m_pHead` at +0x24. Each `SD3DSurfaceNode` links forward via `m_pNext` at +0x04 and stores four matched fields at +0x10 (`m_nWidth`), +0x14 (`m_nHeight`), +0x1C (`m_nFormat`), and +0x24 (`m_nUsage`). Stack parameters: `nWidth` ([esp+0x04]), `nHeight` ([esp+0x08]), `nFormat` ([esp+0x0C]), and `nUsage` ([esp+0x10]), cleaned via `ret 0x10`.
 * 
 * Algorithm and side effects: Pure read-only linear scan starting at `m_pHead`. For each non-null node, compares all four fields in order and returns the first matching node pointer in EAX; if the list is empty or exhausted, returns NULL.
 * 
 * Compiler codegen: Under MSVC .NET 2003 (/O2 /Oy), returning `pNode` both on early match and after loop exit (rather than `return 0;` or `break;`) keeps `push esi; push edi` hoisted before the initial null check while avoiding a redundant `xor eax, eax` on the miss path, matching all 24 instructions including the 16-byte loop alignment `lea esp, [esp+0x0]` with zero stack delta.
 */

#include "je_common.h"

struct SD3DSurfaceNode {
    void* m_pPrev;
    SD3DSurfaceNode* m_pNext;
    unsigned char m_pad08[8];
    unsigned int m_nWidth;
    unsigned int m_nHeight;
    unsigned int m_nReserved18;
    unsigned int m_nFormat;
    unsigned int m_nReserved20;
    unsigned int m_nUsage;
};

class CD3DSurfaceCache {
public:
    unsigned char m_pad00[0x24];
    SD3DSurfaceNode* m_pHead;

    SD3DSurfaceNode* FindSurface(unsigned int nWidth, unsigned int nHeight, unsigned int nFormat, unsigned int nUsage);
};

SD3DSurfaceNode* CD3DSurfaceCache::FindSurface(unsigned int nWidth, unsigned int nHeight, unsigned int nFormat, unsigned int nUsage)
{
    SD3DSurfaceNode* pNode = m_pHead;
    while (pNode != 0) {
        if (pNode->m_nWidth == nWidth &&
            pNode->m_nHeight == nHeight &&
            pNode->m_nFormat == nFormat &&
            pNode->m_nUsage == nUsage) {
            return pNode;
        }
        pNode = pNode->m_pNext;
    }
    return pNode;
}
