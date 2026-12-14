// Function: je_render_00627ac0
// Address:  0x00627ac0 (500 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:56:53.089Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00627ac0
/*
 * Notes:
 * CAurAABBTree::FixupNodePointers recursively relocates serialized relative offsets into live pointers for every left and right child node in an Aurora Engine binary AABB collision tree after loading a binary model/walkmesh blob into memory.
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the CAurAABBTree owner object (preserved across recursive calls).
 * - pNode ([esp+0x18] on entry): current CAurAABBNode* being relocated.
 * - nBaseOffset ([esp+0x1c] on entry): base memory address of the loaded binary model data buffer added to every non-null child offset.
 * - nFlags ([esp+0x20] on entry): forwarded 32-bit parameter passed unchanged to recursive invocations.
 * - CAurAABBNode+0x18 (m_pLeft), +0x1c (m_pRight): left and right child node pointers stored as relative byte offsets on disk and converted to absolute pointers in place.
 * 
 * Algorithm and side effects:
 * 1. If pNode->m_pLeft is non-null, adds nBaseOffset to m_pLeft in place and recurses on the relocated left child.
 * 2. If pNode->m_pRight is non-null, adds nBaseOffset to m_pRight in place and recurses on the relocated right child.
 * Modifies the binary tree nodes in place; assumes pNode itself is non-null and child offsets are zero for leaf pointers.
 * 
 * Compiler codegen notes:
 * Compiled with #pragma inline_recursion(on) under MSVC 7.1 /O2 /Ob2, which automatically unrolls the binary recursion three levels deep (emitting 11 recursive calls for the deeper branches) and converts the rightmost tail-recursive call into an iterative jump back to L8, matching all 193 instructions and 500 bytes exactly.
 */

#pragma inline_recursion(on)

struct CAurAABBNode {
    unsigned char m_pad00[0x18];
    CAurAABBNode* m_pLeft;
    CAurAABBNode* m_pRight;
};

struct CAurAABBTree {
    void FixupNodePointers(CAurAABBNode* pNode, unsigned int nBaseOffset, int nFlags);
};

void CAurAABBTree::FixupNodePointers(CAurAABBNode* pNode, unsigned int nBaseOffset, int nFlags) {
    if (pNode->m_pLeft != 0) {
        pNode->m_pLeft = (CAurAABBNode*)((unsigned int)pNode->m_pLeft + nBaseOffset);
        FixupNodePointers(pNode->m_pLeft, nBaseOffset, nFlags);
    }
    if (pNode->m_pRight != 0) {
        pNode->m_pRight = (CAurAABBNode*)((unsigned int)pNode->m_pRight + nBaseOffset);
        FixupNodePointers(pNode->m_pRight, nBaseOffset, nFlags);
    }
}
