// Function: je_crt_00643610
// Address:  0x00643610 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:46:47.426Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643610
/*
 * Notes:
 * CRBTreeMap::AllocateNode (0x00643610, Engine_Runtime_CRT.cpp) is a 63-byte __thiscall helper implementing the MSVC 7.1 Dinkumware std::_Tree::_Buynode pattern for a red-black tree storing an 8-byte key-value payload (`TreeValuePair`).
 * 
 * Parameters & Layout:
 * - Takes five stack arguments (`pLeft` at +0x4, `pParent` at +0x8, `pRight` at +0xc, `const TreeValuePair& rVal` at +0x10, `char cColor` at +0x14), cleaned by the callee via `ret 0x14`.
 * - Allocates a 24-byte (`0x18`) `CRBTreeNode` with layout:
 *   - `+0x00`: `CRBTreeNode* m_pLeft`
 *   - `+0x04`: `CRBTreeNode* m_pParent`
 *   - `+0x08`: `CRBTreeNode* m_pRight`
 *   - `+0x0c`: `TreeValuePair m_Value` (8 bytes, two 32-bit words copied from `rVal`)
 *   - `+0x14`: `char m_cColor` (red/black flag)
 *   - `+0x15`: `char m_cIsNil` (initialized to 0 for non-sentinel nodes)
 * 
 * Algorithm & Side Effects:
 * - Allocates 24 bytes via global `::operator new` (0x006b27aa).
 * - If allocation succeeds (`pNode != NULL`), initializes all fields via placement construction and returns `pNode` in EAX; if allocation returns `NULL`, skips initialization and returns `NULL` directly.
 * 
 * Codegen Notes:
 * - Explicit `::operator new` followed by a null-guarded placement `new` allows the null branch to jump straight to the shared `ret 0x14` (with EAX already 0) without emitting a redundant `xor eax, eax; ret 0x14` epilogue.
 */

#include "je_common.h"
#include <new>

struct TreeValuePair {
    uint32_t m_nKey;
    uint32_t m_nValue;
};

struct CRBTreeNode {
    CRBTreeNode* m_pLeft;
    CRBTreeNode* m_pParent;
    CRBTreeNode* m_pRight;
    TreeValuePair m_Value;
    char m_cColor;
    char m_cIsNil;

    CRBTreeNode(CRBTreeNode* pLeft, CRBTreeNode* pParent, CRBTreeNode* pRight,
                const TreeValuePair& rVal, char cColor)
        : m_pLeft(pLeft),
          m_pParent(pParent),
          m_pRight(pRight),
          m_Value(rVal),
          m_cColor(cColor),
          m_cIsNil(0)
    {
    }
};

class CRBTreeMap {
public:
    CRBTreeNode* AllocateNode(CRBTreeNode* pLeft,
                              CRBTreeNode* pParent,
                              CRBTreeNode* pRight,
                              const TreeValuePair& rVal,
                              char cColor);
};

CRBTreeNode* CRBTreeMap::AllocateNode(CRBTreeNode* pLeft,
                                      CRBTreeNode* pParent,
                                      CRBTreeNode* pRight,
                                      const TreeValuePair& rVal,
                                      char cColor)
{
    CRBTreeNode* pNode = static_cast<CRBTreeNode*>(::operator new(sizeof(CRBTreeNode)));
    if (pNode != 0) {
        new (pNode) CRBTreeNode(pLeft, pParent, pRight, rVal, cColor);
    }
    return pNode;
}
