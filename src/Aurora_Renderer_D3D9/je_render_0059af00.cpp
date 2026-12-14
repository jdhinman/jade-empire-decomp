// Function: je_render_0059af00
// Address:  0x0059af00 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:03:37.096Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059af00
/*
 * Notes:
 * CAurRenderNode::SetVisible (Aurora_Renderer_D3D9.cpp) is a __thiscall state setter on a renderer scene node that checks whether the node is currently locked via virtual slot 13 (+0x34), updates a boolean visibility flag at offset +0xAE, and registers the node into a global pending-node list when enabled.
 * 
 * Struct layout and globals (this in ECX):
 * - +0x00: vtable pointer — slot 13 (+0x34) is virtual bool IsLocked().
 * - +0xAE: bool m_bVisible — 1-byte visibility/active flag written when unlocked.
 * - g_PendingRenderNodes: global container (CAurRenderNodeList) whose PushBack(CAurRenderNode* const&) appends a node pointer by const reference.
 * 
 * Parameters and behavior:
 * - Takes a single bool argument bVisible on the stack ([esp+0x4], callee-cleaned via ret 0x4).
 * - Calls this->IsLocked(); if it returns true (non-zero AL), exits immediately without changing m_bVisible or touching g_PendingRenderNodes.
 * - Otherwise writes m_bVisible = bVisible.
 * - If bVisible is true, appends this to g_PendingRenderNodes via PushBack(const&).
 * 
 * Compiler codegen (MSVC 7.1 /O2):
 * - Preserves this in ESI across the virtual call.
 * - Because bVisible is dead once tested, MSVC reuses the incoming stack argument slot ([esp+0x8] after push esi) to hold the temporary CAurRenderNode* passed by const reference to PushBack (lea ecx,[esp+0x8]; push ecx; mov ecx,offset g_PendingRenderNodes; mov [esp+0xc],esi; call).
 */

#include "je_common.h"

class CAurRenderNode;

class CAurRenderNodeList {
public:
    void PushBack(CAurRenderNode* const& pNode);
};

extern CAurRenderNodeList g_PendingRenderNodes;

class CAurRenderNode {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual bool IsLocked();

    unsigned char m_pad04[0xAA];
    bool m_bVisible;

    void SetVisible(bool bVisible);
};

void CAurRenderNode::SetVisible(bool bVisible)
{
    if (!IsLocked()) {
        m_bVisible = bVisible;
        if (bVisible) {
            CAurRenderNode* pSelf = this;
            g_PendingRenderNodes.PushBack(pSelf);
        }
    }
}
