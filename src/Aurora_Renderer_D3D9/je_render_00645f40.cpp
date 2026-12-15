// Function: je_render_00645f40
// Address:  0x00645f40 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:11:07.426Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00645f40
/*
 * Notes:
 * CRenderResourceMap::EraseByKey (VA 0x00645f40, 88 bytes, Aurora_Renderer_D3D9.cpp) is the MSVC 7.1 Dinkumware std::_Tree::erase(const key_type&) instantiation for an integer-keyed red-black tree map (with 20-byte key/value payload and _Isnil flag at node offset +0x21) used inside the D3D9 renderer subsystem.
 * 
 * Parameters and types:
 * - this (ECX): CRenderResourceMap* (std::_Tree instance).
 * - nKey ([esp+0x4] on entry, callee-cleaned via ret 0x4): const int& reference to the key to erase.
 * - Return value (EAX): uint32_t count of erased elements (0 or 1 for unique-key maps, or >= 0 for multimaps).
 * 
 * Algorithm and side effects:
 * 1. Calls EqualRange(nKey) (VA 0x00643880, std::_Tree::equal_range) into an 8-byte stack pair { first, second } representing the half-open iterator range [first, last) matching nKey.
 * 2. Extracts first into ebx and last into edi, ending the lifetime of the pair buffer.
 * 3. Initializes uint32_t nCount = 0 and invokes ComputeTreeDistance(first, last, nCount, CBidirectionalIterTag()) (VA 0x006436d0, std::_Distance2 for bidirectional iterators), which walks from first to last incrementing nCount.
 * 4. Calls EraseRange(first, last) (VA 0x00645590, std::_Tree::erase(iterator, iterator)) to unlink and free all matching nodes; its unused 4-byte iterator return value is written into the reused stack slot formerly holding the pair.
 * 5. Returns nCount in EAX.
 * 
 * Compiler codegen notes (MSVC .NET 2003 /O2):
 * - Local frame is 8 bytes (sub esp, 0x8) for the EqualRange return pair; scoping the pair before ComputeTreeDistance allows MSVC to reuse its stack slot for the hidden return buffer of EraseRange instead of expanding the frame to 0xC.
 * - Once nKey is consumed by EqualRange, MSVC reuses the incoming parameter stack slot ([esp+0x18] after pushes) for both nCount and the 1-byte empty CBidirectionalIterTag argument passed to ComputeTreeDistance.
 */

#include "je_common.h"

struct CRenderTreeNode {
    CRenderTreeNode* m_pLeft;
    CRenderTreeNode* m_pParent;
    CRenderTreeNode* m_pRight;
    int m_nKey;
    uint8_t m_pad10[0x10];
    uint8_t m_nColor;
    uint8_t m_bIsNil;
};

struct CRenderTreeIterator {
    CRenderTreeNode* m_pNode;
};

struct CRenderTreeRange {
    CRenderTreeIterator first;
    CRenderTreeIterator second;
};

struct CBidirectionalIterTag {};

extern "C" void ComputeTreeDistance(
    CRenderTreeIterator first,
    CRenderTreeIterator last,
    uint32_t& nCount,
    CBidirectionalIterTag tag);

class CRenderResourceMap {
public:
    CRenderTreeRange EqualRange(const int& nKey);
    CRenderTreeIterator EraseRange(CRenderTreeIterator first, CRenderTreeIterator last);

    uint32_t EraseByKey(const int& nKey);
};

uint32_t CRenderResourceMap::EraseByKey(const int& nKey)
{
    CRenderTreeIterator first;
    CRenderTreeIterator last;
    {
        CRenderTreeRange range = EqualRange(nKey);
        first = range.first;
        last = range.second;
    }
    uint32_t nCount = 0;
    CBidirectionalIterTag tag;
    ComputeTreeDistance(first, last, nCount, tag);
    EraseRange(first, last);
    return nCount;
}
