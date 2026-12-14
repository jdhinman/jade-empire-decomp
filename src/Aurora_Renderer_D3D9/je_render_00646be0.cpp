// Function: je_render_00646be0
// Address:  0x00646be0 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:07:06.665Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00646be0
/*
 * Notes:
 * CAurResourceTree::CAurResourceTree is the constructor (with inlined _Init) for a Dinkumware MSVC 7.1 red-black tree container (std::map / std::set instantiation) used inside the Direct3D 9 Aurora renderer subsystem (thiscall, 0 stack parameters, returns this in EAX).
 * 
 * Parameters:
 * - this (ECX): Pointer to the uninitialized CAurResourceTree container instance.
 * 
 * Key struct layout:
 * CAurResourceTree:
 * - +0x00: m_nComparatorPad (empty base / comparator / allocator storage).
 * - +0x04: m_pHead (CAurTreeNode*, sentinel head node _Myhead).
 * - +0x08: m_nSize (uint32_t, element count _Mysize).
 * 
 * CAurTreeNode (0x20 bytes, allocated by AllocHeadNode):
 * - +0x00: m_pLeft (left child / leftmost pointer).
 * - +0x04: m_pParent (parent / root pointer).
 * - +0x08: m_pRight (right child / rightmost pointer).
 * - +0x0C..+0x1B: 16-byte key/value payload storage.
 * - +0x1C: m_cColor (1 = black, initialized by AllocHeadNode).
 * - +0x1D: m_bIsNil (sentinel flag, set to 1 here).
 * 
 * Algorithm & side effects:
 * Allocates the 32-byte sentinel head node via AllocHeadNode(), stores it in m_pHead, marks m_bIsNil = 1, self-links m_pParent, m_pLeft, and m_pRight to m_pHead to represent an empty tree, zeroes m_nSize, and returns this.
 * 
 * Compiler codegen notes:
 * Accessing m_pHead through this without a local cache naturally reproduces MSVC 7.1's three redundant `mov eax, [esi+0x4]` reloads caused by pointer-aliasing rules after byte and pointer stores through m_pHead (15 instructions, 43 bytes).
 */

#include "je_common.h"

struct CAurTreeNode {
    CAurTreeNode* m_pLeft;
    CAurTreeNode* m_pParent;
    CAurTreeNode* m_pRight;
    uint8_t m_valueStorage[0x10];
    uint8_t m_cColor;
    uint8_t m_bIsNil;
    uint8_t m_pad1E[2];
};

class CAurResourceTree {
public:
    uint32_t m_nComparatorPad;
    CAurTreeNode* m_pHead;
    uint32_t m_nSize;

    CAurTreeNode* AllocHeadNode();
    CAurResourceTree();
};

CAurResourceTree::CAurResourceTree() {
    this->m_pHead = this->AllocHeadNode();
    this->m_pHead->m_bIsNil = 1;
    this->m_pHead->m_pParent = this->m_pHead;
    this->m_pHead->m_pLeft = this->m_pHead;
    this->m_pHead->m_pRight = this->m_pHead;
    this->m_nSize = 0;
}
