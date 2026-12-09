// Function: je_game_0050ff00
// Address:  0x0050ff00 (227 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:10:37.587Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050ff00
/*
 * Notes:
 * Recursively propagates node attributes down a binary hierarchy of game-logic tree nodes (BioWare_GameLogic.cpp), updating a 2-bit mode bitfield pre-order before recursing and copying the remaining scalar parameters, 3-bit type bitfield, and 8-byte 2D position post-order.
 * 
 * Parameters and Struct Layout (CCombatTreeNode, __thiscall, ECX = this):
 * - +0x00: Vector2 m_vPosition (8 bytes copied as two consecutive DWORDs via one shared child pointer load).
 * - +0x0a: unsigned short bitfield word containing m_nTypeBits : 3 (bits 0..2, mask 0x07) and m_nModeBits : 2 (bits 3..4, mask 0x18).
 * - +0x0c..+0x20: six 32-bit scalar parameters (m_nParam0C, m_nParam10, m_nParam14, m_nParam18, m_nParam1C, m_nParam20).
 * - +0x30: CCombatTreeNode* m_pLeft; +0x34: CCombatTreeNode* m_pRight.
 * 
 * Algorithm and Side Effects:
 * - Checks m_pLeft (+0x30): if non-null, copies m_nModeBits (mask 0x18) into the child, recurses via m_pLeft->PropagateAttributes(), and then copies m_nParam18, m_nParam0C, m_nTypeBits (mask 0x07), m_nParam10, m_nParam14, m_nParam1C, m_nParam20, and m_vPosition from this into m_pLeft.
 * - Performs the identical sequence for m_pRight (+0x34).
 * 
 * Compiler Codegen Notes:
 * - Loading m_pLeft / m_pRight into a local pointer before the null test emits mov eax, [esi+0x30/0x34]; test eax, eax; je and fixes the commutative xor cl operand order on the m_pRight m_nTypeBits copy, while subsequent member writes through m_pLeft / m_pRight reload the child pointer each time under MSVC 7.1 alias rules except for the 8-byte Vector2 aggregate copy.
 */

#include "je_common.h"

struct CCombatTreeNode {
    Vector2 m_vPosition;           // +0x00 (8 bytes: +0x00, +0x04)
    unsigned short m_nPad08;       // +0x08
    unsigned short m_nTypeBits : 3;  // +0x0a bits 0..2 (mask 0x07)
    unsigned short m_nModeBits : 2;  // +0x0a bits 3..4 (mask 0x18)
    unsigned short m_nOtherBits : 11;
    int m_nParam0C;                // +0x0c
    int m_nParam10;                // +0x10
    int m_nParam14;                // +0x14
    int m_nParam18;                // +0x18
    int m_nParam1C;                // +0x1c
    int m_nParam20;                // +0x20
    unsigned char m_pad24[0x0c];   // +0x24..+0x2f
    CCombatTreeNode* m_pLeft;      // +0x30
    CCombatTreeNode* m_pRight;     // +0x34

    void PropagateAttributes();
};

void CCombatTreeNode::PropagateAttributes()
{
    CCombatTreeNode* pLeft = m_pLeft;
    if (pLeft != 0) {
        pLeft->m_nModeBits = m_nModeBits;
        m_pLeft->PropagateAttributes();
        m_pLeft->m_nParam18 = m_nParam18;
        m_pLeft->m_nParam0C = m_nParam0C;
        m_pLeft->m_nTypeBits = m_nTypeBits;
        m_pLeft->m_nParam10 = m_nParam10;
        m_pLeft->m_nParam14 = m_nParam14;
        m_pLeft->m_nParam1C = m_nParam1C;
        m_pLeft->m_nParam20 = m_nParam20;
        m_pLeft->m_vPosition = m_vPosition;
    }

    CCombatTreeNode* pRight = m_pRight;
    if (pRight != 0) {
        pRight->m_nModeBits = m_nModeBits;
        m_pRight->PropagateAttributes();
        m_pRight->m_nParam18 = m_nParam18;
        m_pRight->m_nParam0C = m_nParam0C;
        m_pRight->m_nTypeBits = m_nTypeBits;
        m_pRight->m_nParam10 = m_nParam10;
        m_pRight->m_nParam14 = m_nParam14;
        m_pRight->m_nParam1C = m_nParam1C;
        m_pRight->m_nParam20 = m_nParam20;
        m_pRight->m_vPosition = m_vPosition;
    }
}
