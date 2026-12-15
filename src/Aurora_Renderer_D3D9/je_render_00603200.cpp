// Function: je_render_00603200
// Address:  0x00603200 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:02:49.101Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00603200
/*
 * Notes:
 * CAurModelInstance::TriggerAnimationIfFlagged(const char* szAnimName) scans the instance's sub-mesh node list for any node carrying the animation-eligible flag bit (0x200) and, on the first match, dispatches the virtual PlayAnimation() method with default playback parameters.
 * 
 * Parameters and object layout (this in ECX, __thiscall, 1 stack argument, ret 0x4):
 * - szAnimName (const char*, [esp + 0x4]): animation name or identifier forwarded as the first argument to virtual PlayAnimation().
 * - [this + 0x00]: vtable pointer; virtual slot +0x18 (index 6) is PlayAnimation(const char*, float, uint32_t, int, float, int).
 * - [this + 0x268]: m_pSubMeshNodes (CAurSubMeshNode**), contiguous array of node pointers.
 * - [this + 0x26c]: m_nNumSubMeshNodes (int), signed element count of m_pSubMeshNodes.
 * - [node + 0x14]: m_nFlags (uint32_t), bitfield tested against 0x200 (bit 1 of byte at +0x15).
 * 
 * Algorithm and side effects:
 * 1. If m_nNumSubMeshNodes <= 0, returns immediately without touching m_pSubMeshNodes.
 * 2. Iterates i from 0 to m_nNumSubMeshNodes - 1, loading each node pointer m_pSubMeshNodes[i].
 * 3. Tests whether (node->m_nFlags & 0x200) is non-zero.
 * 4. On the first node with flag 0x200 set, invokes virtual PlayAnimation(szAnimName, 1.0f, 0x400, 0, -1.0f, 0) via [vtable + 0x18] and immediately returns.
 * 5. If no node has flag 0x200 set, returns without invoking PlayAnimation().
 * 
 * Edge cases and codegen notes:
 * - Safe when m_nNumSubMeshNodes <= 0 (including when m_pSubMeshNodes is NULL in that case).
 * - Under MSVC 7.1 (/O2 /Oy /G7), the compiler narrows (m_nFlags & 0x200) to test BYTE PTR [ebx + 0x15], 0x2, uses add eax, 1 for loop induction under Pentium 4 tuning, and emits separate epilogues for the zero-count, no-match, and match-dispatched exit paths.
 */

#include "je_common.h"

struct CAurSubMeshNode {
    uint8_t m_pad00[0x14];
    uint32_t m_nFlags;
};

class CAurModelInstance {
public:
    virtual ~CAurModelInstance();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void PlayAnimation(const char* szAnimName, float fSpeed, uint32_t nFlags, int nStartOffset, float fDuration, int bLoop);

    uint8_t m_pad04[0x264];
    CAurSubMeshNode** m_pSubMeshNodes;
    int m_nNumSubMeshNodes;

    void TriggerAnimationIfFlagged(const char* szAnimName);
};

void CAurModelInstance::TriggerAnimationIfFlagged(const char* szAnimName) {
    for (int i = 0; i < m_nNumSubMeshNodes; ++i) {
        if (m_pSubMeshNodes[i]->m_nFlags & 0x200) {
            PlayAnimation(szAnimName, 1.0f, 0x400, 0, -1.0f, 0);
            return;
        }
    }
}
