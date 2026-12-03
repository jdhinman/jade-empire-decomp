// Function: je_crt_0051cc70
// Address:  0x0051cc70 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:16:07.478Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051cc70
/*
 * Notes:
 * Purpose: Linearly searches a pointer array embedded inside the owning container object for the first non-null entry equal to the supplied target pointer, returning its zero-based index or -1 if not found. Struct layout: The owning object (`this` in ECX) embeds a 12-byte dynamic pointer array at offset +0x30: `int32_t count` at +0x30, `int32_t capacity` at +0x34, and `void **items` at +0x38. ABI and codegen rationale: Compiled as a __thiscall member function taking one 4-byte stack argument (`void *target`, cleaned with `ret 0x4`). The loop caches `entries.count` into EBX prior to iteration and exits early with `-1` (`or eax, 0xffffffff`) when `count <= 0`. Because `operator[]` is inlined twice in `entries[i] != 0 && entries[i] == target`, MSVC 2003 emits two bounds checks (`index < 0 || index >= count`) invoking the engine assertion reporter (`je_res_006531f0`) via the global system singleton's logger pointer at `+0x8` with line number `0x72b` (1835) and flag `0`. Because the external call may alias memory, MSVC reloads `entries.items` from `[edi+0x38]` after each check (first into ECX, then into EAX) and preserves the exact `je` skip on null entries. Edge cases: Empty or negative-count arrays immediately return -1 without reading `items` or loading the stack argument. Passing `NULL` (`target == 0`) always returns -1 because null slots are explicitly skipped before equality comparison. Out-of-bounds assertion logging does not abort in-function; execution falls through to index `items[i]`.
 */

#include "je_common.h"

struct ALogger { void Report(int line, const char *file, int flags); };
struct ASys { uint32_t pad00; uint32_t pad04; ALogger *logger; };
extern ASys *g_as_v2;
static const char g_file_v2[] = "x";

struct Find_v2 {
    uint32_t pad00[0xc];
    int32_t count;
    uint32_t pad34;
    uint32_t **items;

    int32_t sub_0051cc70(uint32_t value);
};

int32_t Find_v2::sub_0051cc70(uint32_t value)
{
    int32_t n = count;
    for (int32_t i = 0; i < n; i = i + 1)
    {
        if (i < 0 || i >= count) g_as_v2->logger->Report(0x72b, g_file_v2, 0);
        if (items[i] != 0)
        {
            if (i < 0 || i >= count) g_as_v2->logger->Report(0x72b, g_file_v2, 0);
        }
        if (items[i] == (void *)value) return i;
    }
    return -1;
}
