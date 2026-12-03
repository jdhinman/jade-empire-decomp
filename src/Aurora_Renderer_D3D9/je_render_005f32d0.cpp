// Function: je_render_005f32d0
// Address:  0x005f32d0 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:55:23.455Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f32d0
/*
 * Notes:
 * Aurora D3D9 renderer compact dynamic array RemoveAt for 24-byte elements (6 dwords, e.g. draw-call or light record with 6x32-bit fields). Layout: this+0 = pointer to element array, this+4 = signed count. Behavior: pre-decrements count, returns immediately (callee cleans 4 bytes, no saves) when index >= new count which covers removing the last element; otherwise shifts every trailing element down one slot via struct assignment m_pItems[i]=m_pItems[i+1] and returns. Loop codegen: byte offset in ESI as index*0x18 via lea+shifts plus 0x18 stride, index counter in EDX, base reload from [ECX] each iteration, source pointer in EDI as dest+0x18 with the final dword copied through EDI itself. Caller sub_005f3a50. Safe for modders: bounds are index<oldCount-1 for moves, index==oldCount-1 for count-only pop; negative index would underflow the lea offset, so validate index>=0 before calling.
 */

struct RenderItem { int a; int b; int c; int d; int e; int f; };
class RenderList {
public:
    RenderItem* m_pItems;
    int m_nCount;
    void RemoveAt(int nIndex);
};
void RenderList::RemoveAt(int nIndex) {
    m_nCount--;
    if (nIndex < m_nCount) {
        for (; nIndex < m_nCount; nIndex++) {
            m_pItems[nIndex] = m_pItems[nIndex + 1];
        }
    }
}
