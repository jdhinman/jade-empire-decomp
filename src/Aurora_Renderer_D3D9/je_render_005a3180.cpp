// Function: je_render_005a3180
// Address:  0x005a3180 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:31:51.775Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a3180
/*
 * Notes:
 * CAuroraSceneNode::SetRenderFlagRecursive (Aurora_Renderer_D3D9.cpp) propagates a 32-bit render flag or state argument recursively across all direct children of an Aurora scene-graph node via virtual dispatch.
 * 
 * Parameters and object layout:
 * - Implicit __thiscall receiver (this in ECX): CAuroraSceneNode instance containing a child-node pointer array (CExoArrayList<CAuroraSceneNode*> layout):
 *   - m_pChildren (CAuroraSceneNode**) at byte offset +0x2C
 *   - m_nChildCount (int) at byte offset +0x30
 * - nFlag (int, stack arg [esp+0x4]): 32-bit flag/parameter forwarded unchanged to each child node's vtable slot 42 (+0xA8).
 * 
 * Algorithm and edge cases:
 * - Checks m_nChildCount <= 0 up front; if the node has no children, returns immediately without pushing EBX or touching m_pChildren.
 * - Loops i from 0 to m_nChildCount - 1, reloading m_pChildren (+0x2C) and m_nChildCount (+0x30) each iteration (safe against child list resizing/mutation during traversal) and dispatching m_pChildren[i]->SetRenderFlagRecursive(nFlag) via vtable +0xA8.
 * - Assumes every element in m_pChildren[0..m_nChildCount-1] is non-NULL.
 * 
 * Codegen notes:
 * - Compiled under MSVC 7.1 (/O2 /G7 /Oy), keeping this in EDI, loop index in ESI, and lazily spilling/loading nFlag into EBX inside the loop guard. Pentium 4 tuning emits "add esi, 1" rather than "inc esi", matching all 20 instructions exactly.
 */

#include "je_common.h"

class CAuroraSceneNode {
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
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void SetRenderFlagRecursive(int nFlag);

    unsigned char m_pad4[0x28];
    CAuroraSceneNode** m_pChildren;
    int m_nChildCount;
};

void CAuroraSceneNode::SetRenderFlagRecursive(int nFlag) {
    for (int i = 0; i < m_nChildCount; ++i) {
        m_pChildren[i]->SetRenderFlagRecursive(nFlag);
    }
}
