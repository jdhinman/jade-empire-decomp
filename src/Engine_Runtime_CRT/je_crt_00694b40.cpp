// Function: je_crt_00694b40
// Address:  0x00694b40 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:12.899Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694b40
/*
 * Notes:
 * Purpose: Allocates a new 12-byte ListNode initialized from source->GetValue() and appends the resulting pointer to the container's embedded dynamic pointer array at this+0x190, always returning 1 (success).
 * 
 * Struct Layout & Offsets:
 * - NodeContainer + 0x190 (NodeArray m_nodes): Embedded dynamic array descriptor.
 * - NodeArray + 0x00 (this + 0x190, int32_t m_count): Current element count, incremented by Grow(5) before writing the new tail entry.
 * - NodeArray + 0x10 (this + 0x1A0, ListNode** m_data): Heap-allocated pointer buffer indexed at [m_count - 1].
 * - ListNode (sizeof == 0x0C): 12-byte heap object constructed via je_crt_006534b0(int32_t) with the value returned by je_crt_00653f10() on source.
 * 
 * ABI & Codegen Rationale:
 * - Non-static __thiscall member function taking 1 stack parameter (SourceObject* source) and cleaning 4 bytes on return (ret 0x4), returning int32_t 1 (mov eax, 1).
 * - Compiled with MSVC .NET 2003 /EHsc: the new ListNode(source->GetValue()) expression invokes global operator new(0x0C) (je_crt_006b27aa) and installs an fs:0x0 SEH frame saving the raw allocation pointer at [esp+0x0C] with EH state 0 so operator delete runs if GetValue() or the ListNode constructor throws. After construction completes (or is skipped on null allocation), EH state resets to -1 alongside the call setup for m_nodes.Grow(5) (je_game_00693f50).
 * 
 * Edge Cases & Modding Notes:
 * - If operator new(12) returns NULL, neither source->GetValue() nor ListNode::ListNode is called, and NULL is written into m_data[m_count - 1] after Grow(5) still expands the array.
 * - The hardcoded growth granularity argument (5) passed to je_game_00693f50 controls capacity reallocation increments; hooks altering allocation chunking or tracking appended nodes should intercept this call or inspect m_data[m_count - 1] immediately after it returns.
 * - Passing a NULL source pointer when allocation succeeds will forward ecx == 0 into je_crt_00653f10.
 */

#include "je_common.h"

struct SourceObject {
    int32_t GetValue();
};

struct ListNode {
    uint32_t m_field0;
    uint32_t m_field4;
    uint32_t m_field8;
    ListNode(int32_t value);
};

struct NodeArray {
    int32_t m_count;
    uint32_t m_pad4;
    uint32_t m_pad8;
    uint32_t m_padC;
    ListNode** m_data;
    void Grow(int32_t delta);
};

class NodeContainer {
public:
    uint8_t m_pad[0x190];
    NodeArray m_nodes;
    int32_t sub_00694b40(SourceObject* source);
};

int32_t NodeContainer::sub_00694b40(SourceObject* source) {
    ListNode* node = new ListNode(source->GetValue());
    m_nodes.Grow(5);
    m_nodes.m_data[m_nodes.m_count - 1] = node;
    return 1;
}
