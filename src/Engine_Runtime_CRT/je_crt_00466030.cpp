// Function: je_crt_00466030
// Address:  0x00466030 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:39:43.859Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00466030
/*
 * Notes:
 * Purpose: Iterates through an embedded dynamic pointer array at this+0x30 and removes and frees entries whose first 32-bit field (key at item+0x00) equals the uint32_t argument.
 * 
 * Struct layout and offsets:
 * - Container+0x30: embedded ItemArray (12 bytes): int32_t count at +0x00 (this+0x30), uint32_t capacity at +0x04 (this+0x34), ListItem** items at +0x08 (this+0x38).
 * - ListItem+0x00: uint32_t key compared against the stack parameter.
 * - Global assert manager pointer (g_pAssertSys) holds an AssertLogger* at +0x08 whose __thiscall Report(0x72b, file, 0) helper (je_res_006531f0) is called when an array index is out of bounds.
 * - Removal invokes ItemArray::RemoveAt(int32_t) (je_crt_0057ebe0, __thiscall on &m_items) followed by __cdecl deallocation (je_crt_006b2306) of the removed pointer.
 * 
 * ABI and codegen rationale:
 * - Uses __thiscall (this in ecx, 1 stack argument cleaned with ret 0x4). Declaring m_items directly as a struct member at offset 0x30 instead of taking an explicit local reference/pointer lets MSVC .NET 2003 (/O2 /Ob2 /Oy) emit cmp DWORD PTR [ecx+0x30], esi followed by lea edi, [ecx+0x30] and jle, matching the exact prologue and register scheduling.
 * - Keeping count as a normal int32_t with an inlined operator[] naturally retains both bounds-check guards because the external assertion, RemoveAt, and free calls inhibit hoisting count across loop iterations.
 * 
 * Edge cases:
 * - When m_items.count <= 0, the function exits immediately without pushing ebx or ebp.
 * - Because the loop increments i unconditionally after RemoveAt(i), if two consecutive elements match the target key, the second element shifts into slot i and will be skipped on the next iteration; mods relying on removing duplicate keys should be aware of this original-engine quirk.
 * - Out-of-bounds indices trigger assertion line 0x72b (1835) via the logger before indexing items[i].
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int line, const char *file, int flags);
};
struct AssertSys {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};
extern AssertSys *g_pAssertSys;
static const char g_szAssertFile[] = "x";

struct ListItem {
    uint32_t key;
};

struct ItemArray {
    int32_t count;
    uint32_t capacity;
    ListItem **items;

    ListItem *operator[](int32_t index) {
        if (index < 0 || index >= count) {
            g_pAssertSys->logger->Report(0x72b, g_szAssertFile, 0);
        }
        return items[index];
    }
    void RemoveAt(int32_t index);
};

extern "C" void free_item(void *p);

struct Container {
    uint8_t pad00[0x30];
    ItemArray m_items;

    void sub_00466030(uint32_t value);
};

void Container::sub_00466030(uint32_t value) {
    for (int32_t i = 0; i < m_items.count; ++i) {
        if (m_items[i]->key == value) {
            ListItem *item = m_items[i];
            m_items.RemoveAt(i);
            free_item(item);
        }
    }
}
