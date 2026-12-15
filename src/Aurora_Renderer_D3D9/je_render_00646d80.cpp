// Function: je_render_00646d80
// Address:  0x00646d80 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:20:00.341Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00646d80
/*
 * Notes:
 * Role & Subsystem:
 * CHashTable::EraseByKey(const uint32_t& nKey) (Aurora_Renderer_D3D9.cpp, Dinkumware MSVC 7.1 stdext::_Hash<...>::erase(const key_type&) instantiation) removes all entries matching a given key from a renderer hash table and returns the number of erased elements.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this pointer in ECX, 1 stack argument const uint32_t& nKey at [ESP+0x04] on entry, callee cleans 4 bytes via ret 0x4).
 * - SHashListNode: linked-list node with m_pNext pointer at offset +0x00 (matching Dinkumware std::list::_Node layout used internally by stdext::_Hash).
 * - SHashIterator: 4-byte non-POD wrapper around SHashListNode* m_pNode (with user-defined constructors, so MSVC passes a hidden return-value pointer when returned by value).
 * - SHashIteratorPair: 8-byte pair of (m_first, m_second) iterators with user-defined constructors, also returned via hidden pointer into an 8-byte stack frame (sub esp, 0x8).
 * 
 * Algorithm, Edge Cases & Side Effects:
 * Calls EqualRange(nKey) to obtain the half-open iterator range [first, last) of elements matching nKey. Walks the linked-list nodes from first to last via pNode = pNode->m_pNext, counting the distance nCount (0 if first == last). Then calls EraseRange(first, last) to unlink and destroy all nodes in that range, ignoring the returned post-erase iterator, and returns nCount.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oi /Oy) allocates 8 bytes on the stack for SHashIteratorPair (sub esp, 0x8) and passes its address to EqualRange. Because SHashIterator is non-POD, EraseRange takes a hidden return-value pointer; MSVC reuses the dead nKey parameter stack slot ([esp+0x1c] after pushes) as the temporary return buffer rather than growing the stack frame. The distance loop increments ESI with add esi, 1 while advancing EAX via mov eax, [eax].
 */

struct SHashListNode {
    SHashListNode* m_pNext;
};

struct SHashIterator {
    SHashListNode* m_pNode;

    SHashIterator() {}
    SHashIterator(SHashListNode* pNode) : m_pNode(pNode) {}
};

struct SHashIteratorPair {
    SHashIterator m_first;
    SHashIterator m_second;

    SHashIteratorPair() {}
    SHashIteratorPair(SHashIterator first, SHashIterator second) : m_first(first), m_second(second) {}
};

struct CHashTable {
    SHashIteratorPair EqualRange(const uint32_t& nKey);
    SHashIterator EraseRange(SHashIterator itFirst, SHashIterator itLast);

    uint32_t EraseByKey(const uint32_t& nKey);
};

uint32_t CHashTable::EraseByKey(const uint32_t& nKey) {
    SHashIteratorPair range = EqualRange(nKey);
    uint32_t nCount = 0;
    for (SHashListNode* pNode = range.m_first.m_pNode; pNode != range.m_second.m_pNode; pNode = pNode->m_pNext) {
        nCount += 1;
    }
    EraseRange(range.m_first, range.m_second);
    return nCount;
}
