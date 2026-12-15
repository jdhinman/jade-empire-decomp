// Function: je_crt_00643650
// Address:  0x00643650 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:50:32.238Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643650
/*
 * Notes:
 * Subsystem & Role:
 * Red-black tree sentinel/head node allocator (`CRedBlackTree::AllocateHeadNode`, matching MSVC 7.1 Dinkumware `std::_Tree<...>::_Buynode()`, 55 bytes) in `Engine_Runtime_CRT.cpp`, called by renderer map/set initialization (`0x646710`).
 * 
 * Parameters & Data Layout:
 * - Takes no stack arguments and does not read `this`; returns `CRedBlackTreeNode*` in `EAX`.
 * - `CRedBlackTreeNode` is exactly `0x18` (24) bytes:
 *   - `+0x00`: `CRedBlackTreeNode* m_pLeft`
 *   - `+0x04`: `CRedBlackTreeNode* m_pParent`
 *   - `+0x08`: `CRedBlackTreeNode* m_pRight`
 *   - `+0x0C..+0x13`: 8-byte key/value payload (`m_nKey`, `m_nValue`, left uninitialized for the sentinel head node)
 *   - `+0x14`: `uint8_t m_nColor` (`1` = `_Black` in Dinkumware `<xtree>`)
 *   - `+0x15`: `uint8_t m_bIsNil` (`0` = `false`, subsequently flipped to `1` by `_Init()` for the `_Myhead` sentinel)
 * 
 * Algorithm & Edge Cases:
 * 1. Allocates 24 bytes via `operator new(0x18)` (`0x6b27aa`).
 * 2. Initializes `m_pLeft`, `m_pParent`, and `m_pRight` to `0` using placement `new` (as performed by `std::allocator<Node*>::construct`).
 * 3. Sets `m_nColor = 1` (`_Black`) and `m_bIsNil = 0`, leaving the 8-byte value payload unconstructed, and returns the node pointer.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy`. Because `std::allocator::construct` expands to placement `new`, MSVC emits a null-pointer guard (`test ptr, ptr; je`) before each of the three pointer stores (`[eax]`, `[eax+4]`, `[eax+8]`) even though `eax` comes directly from `operator new` and `eax+4`/`eax+8` are field addresses.
 */

#include "je_common.h"

void* operator new(size_t nSize);
inline void* operator new(size_t, void* pWhere) { return pWhere; }

struct CRedBlackTreeNode {
    CRedBlackTreeNode* m_pLeft;
    CRedBlackTreeNode* m_pParent;
    CRedBlackTreeNode* m_pRight;
    uint32_t m_nKey;
    uint32_t m_nValue;
    uint8_t m_nColor;
    uint8_t m_bIsNil;
};

class CRedBlackTree {
public:
    CRedBlackTreeNode* AllocateHeadNode();
};

CRedBlackTreeNode* CRedBlackTree::AllocateHeadNode() {
    CRedBlackTreeNode* pNode = (CRedBlackTreeNode*)operator new(sizeof(CRedBlackTreeNode));
    new (&pNode->m_pLeft) CRedBlackTreeNode*(0);
    new (&pNode->m_pParent) CRedBlackTreeNode*(0);
    new (&pNode->m_pRight) CRedBlackTreeNode*(0);
    pNode->m_nColor = 1;
    pNode->m_bIsNil = 0;
    return pNode;
}
