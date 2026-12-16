// Function: je_render_005ddfe0
// Address:  0x005ddfe0 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:08:44.344Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ddfe0
/*
 * Notes:
 * Subsystem: Aurora D3D9 Renderer / Scene Graph Link Management (Aurora_Renderer_D3D9.cpp). Function je_render_005ddfe0 (VA 0x005DDFE0, 124 bytes) is the removal counterpart to je_render_005ddf20: RenderNode::RemoveLink(RenderNode *parent) finds the first RenderLink entry in this node's link list whose m_pParent matches the specified parent node, destroys and frees that RenderLink (unlinking it from parent->m_aLinks inside ~RenderLink()), and compacts this->m_aLinks via CExoArrayList::DelIndex(i).
 * 
 * ABI & Register Mapping: __thiscall with 1 stack argument (RenderNode *parent at [esp+0x10] after push esi/edi/ebx, callee cleans 4 bytes via ret 0x4, void return). `this` enters in ECX and is saved in EDI; loop index `i` is in ESI; m_aLinks.num is loaded into ECX for the search loop, m_aLinks.element in EDX, and element[i] in EBP/EBX.
 * 
 * Struct Layouts & Relationships: RenderNode holds a 4-byte header/vptr at +0x00 followed by CExoArrayList<RenderLink*> m_aLinks at +0x04 (T *element at +0x04, int32_t num at +0x08, int32_t array_size at +0x0C). RenderLink is 4 bytes with RenderNode *m_pParent at +0x00. Callees: je_game_0042157e (CExoArrayList<RenderLink*>::Remove(const RenderLink*&), invoked from inlined ~RenderLink() when m_pParent != NULL with &pSelf on stack) and je_crt_006b2306 (scalar operator delete). Callers: je_game_00422b90 and je_game_00422fd0.
 * 
 * Edge Cases & Invariants: If m_aLinks.num <= 0, returns immediately without pushing EBX/EBP. If element[i] is NULL, the delete null-check skips ~RenderLink() and operator delete while still compacting slot i. Only the first matching parent link is removed (early return after DelIndex).
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Inlining BioWare's authentic CExoArrayList::DelIndex(int32_t idx) which reuses its parameter directly in `for (; idx < num; idx++)` (without an outer `if (i < num)` guard or separate `j` local) makes VC7.1 emit the exact `add dword ptr [edi+8], -1; cmp esi, [edi+8]; mov eax, esi; jge` sequence without hoisting `num` into ECX or sinking `mov eax, esi` past `jge`, achieving a 100% 54-instruction match.
 */

#include "je_common.h"

template <class T>
struct CExoArrayList {
    T *element;
    int32_t num;
    int32_t array_size;

    void Remove(const T &t);
    void DelIndex(int32_t idx) {
        num--;
        for (; idx < num; idx++) {
            element[idx] = element[idx + 1];
        }
    }
};

struct RenderNode;

struct RenderLink {
    RenderNode *m_pParent;

    ~RenderLink();
};

struct RenderNode {
    uint32_t m_nField00;
    CExoArrayList<RenderLink *> m_aLinks;

    void RemoveLink(RenderNode *parent);
};

inline RenderLink::~RenderLink() {
    if (m_pParent != 0) {
        RenderLink *pSelf = this;
        m_pParent->m_aLinks.Remove(pSelf);
    }
}

void RenderNode::RemoveLink(RenderNode *parent) {
    for (int32_t i = 0; i < m_aLinks.num; i++) {
        if (m_aLinks.element[i]->m_pParent == parent) {
            delete m_aLinks.element[i];
            m_aLinks.DelIndex(i);
            return;
        }
    }
}
