// Function: je_crt_00643410
// Address:  0x00643410 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:19:03.039Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643410
/*
 * Notes:
 * CAuroraRBTree::BuyNode (VA 0x00643410, 73 bytes, Engine_Runtime_CRT.cpp) is a Dinkumware/MSVC 7.1 red-black tree node allocator (`std::_Tree::_Buynode`) specialized for a 12-byte value payload, allocating and initializing a 28-byte (`0x1c`) tree node.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, unused in body): Owning red-black tree container (`__thiscall`, cleans 20 bytes via `ret 0x14`).
 * - `pLeft` (`[esp+0x4]`, `STreeNode*`): Left child pointer stored at node offset `+0x00`.
 * - `pParent` (`[esp+0x8]`, `STreeNode*`): Parent pointer stored at node offset `+0x04`.
 * - `pRight` (`[esp+0xc]`, `STreeNode*`): Right child pointer stored at node offset `+0x08`.
 * - `rVal` (`[esp+0x10]`, `const STreeValue12&`): Reference to a 12-byte POD value copied into node offsets `+0x0c..+0x17`.
 * - `nColor` (`[esp+0x14]`, `char`): Red-black tree node color byte stored at node offset `+0x18`.
 * - Node layout (`STreeNode`, size `0x1c` = 28 bytes): `m_pLeft` (`+0x00`), `m_pParent` (`+0x04`), `m_pRight` (`+0x08`), `m_value` (`+0x0c`, 12 bytes), `m_nColor` (`+0x18`), `m_bIsNil` (`+0x19`, initialized to `0`), plus 2 bytes of tail alignment padding.
 * 
 * Algorithm & Edge Cases:
 * - Calls global `::operator new(0x1c)` (`0x006b45b7`). If allocation returns `NULL`, skips initialization and returns `NULL` directly in `eax`. Otherwise populates the three link pointers, copies the 12-byte value struct across three 32-bit moves, writes `m_nColor`, clears `m_bIsNil = 0`, and returns the initialized node pointer.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (`/O2 /Ob2 /Oy`) defers `push esi` until inside the non-null branch (`test eax, eax; je ret_0x14`) so the null path exits directly at `ret 0x14` without a separate `xor eax, eax` epilogue, and performs the 12-byte struct copy via `lea edx, [eax+0xc]` and three dword moves.
 */

#include "je_common.h"

struct STreeValue12 {
    uint32_t m_nKey;
    uint32_t m_nData0;
    uint32_t m_nData1;
};

struct STreeNode {
    STreeNode* m_pLeft;
    STreeNode* m_pParent;
    STreeNode* m_pRight;
    STreeValue12 m_value;
    char m_nColor;
    char m_bIsNil;
};

class CAuroraRBTree {
public:
    STreeNode* BuyNode(STreeNode* pLeft, STreeNode* pParent, STreeNode* pRight, const STreeValue12& rVal, char nColor);
};

STreeNode* CAuroraRBTree::BuyNode(STreeNode* pLeft, STreeNode* pParent, STreeNode* pRight, const STreeValue12& rVal, char nColor) {
    STreeNode* pNode = (STreeNode*)::operator new(sizeof(STreeNode));
    if (pNode != 0) {
        pNode->m_pLeft = pLeft;
        pNode->m_pParent = pParent;
        pNode->m_pRight = pRight;
        pNode->m_value = rVal;
        pNode->m_nColor = nColor;
        pNode->m_bIsNil = 0;
    }
    return pNode;
}
