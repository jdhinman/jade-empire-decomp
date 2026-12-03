// Function: je_render_005ddf20
// Address:  0x005ddf20 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:16:32.005Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ddf20
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x005DDF20, 185 bytes, ret 0x4) that allocates a 4-byte RenderLink referencing the passed RenderNode pointer and appends it to both the parent node's and this node's CExoArrayList<RenderLink*> arrays. Struct layout: RenderNode (this in ecx/ebx and arg1 at [esp+0x20]) has a 4-byte header/vptr at +0x00 followed by a 12-byte CExoArrayList<RenderLink*> at +0x04 (element pointer at +0x04, element count num at +0x08, allocated capacity array_size at +0x0C). RenderLink is 4 bytes containing only m_pParent at +0x00. ABI/codegen rationale: under MSVC .NET 2003 /O2 /EHsc, `m_aLinks.Add(new RenderLink(parent))` naturally generates the fs:0x0 SEH frame with EH state 0 guarding the inlined RenderLink constructor (ensuring operator delete frees the 4-byte operator new allocation from je_crt_006b27aa if parent->m_aLinks.Allocate at je_game_0041fe86 throws) and resets EH state to -1 before appending to this->m_aLinks. CExoArrayList::Add tests `num == array_size` and grows via `Allocate(array_size ? array_size * 2 : 8)` (initial capacity 8, doubling thereafter). Edge cases: if operator new returns NULL, constructor execution is bypassed and NULL is appended to this->m_aLinks; if parent is NULL, m_pParent is initialized to NULL and insertion into parent->m_aLinks is skipped while the newly allocated link is still added to this->m_aLinks.
 */

#include "je_common.h"

template <class T>
struct CExoArrayList {
    T *element;
    int32_t num;
    int32_t array_size;

    void Allocate(int32_t s);
    void Add(T t) {
        if (num == array_size) {
            Allocate(array_size ? array_size * 2 : 8);
        }
        element[num++] = t;
    }
};

struct RenderLink;

struct RenderNode {
    uint32_t m_nField00;
    CExoArrayList<RenderLink *> m_aLinks;

    void sub_005ddf20(RenderNode *parent);
};

struct RenderLink {
    RenderNode *m_pParent;

    RenderLink(RenderNode *parent) : m_pParent(parent) {
        if (parent) {
            parent->m_aLinks.Add(this);
        }
    }
};

void RenderNode::sub_005ddf20(RenderNode *parent) {
    m_aLinks.Add(new RenderLink(parent));
}
