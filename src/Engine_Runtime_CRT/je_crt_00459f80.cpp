// Function: je_crt_00459f80
// Address:  0x00459f80 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:29:14.580Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459f80
/*
 * Notes:
 * Predicate-driven container lookup: hook the +0x28 sub-object predicate to override every key resolution through this container. Loop re-reads count each iteration, so concurrent growth by the predicate side is honoured. Asserts report-and-continue.
 */

#include "je_common.h"

struct ALogger { void Report(int line, const char *file, int flags); };
struct ASys { uint32_t pad00; uint32_t pad04; ALogger *logger; };
extern ASys *g_as_459f80;
static const char g_file_459f80[] = "x";

struct Sub_459f80 { int32_t pred_459f80(int32_t v); };

struct Elem_459f80 {
    uint8_t pad00[0x28];
    Sub_459f80 sub;
};

struct Cont_459f80 {
    uint8_t pad00[0x10];
    int32_t count;
    uint32_t pad14;
    Elem_459f80 **items;

    int32_t sub_00459f80(int32_t v);
};

int32_t Cont_459f80::sub_00459f80(int32_t v)
{
    for (int32_t i = 0; i < *(volatile int32_t *)&count; i = i + 1)
    {
        if (i < 0 || i >= count) g_as_459f80->logger->Report(0x72b, g_file_459f80, 0);
        if (items[i]->sub.pred_459f80(v))
        {
            if (i < 0 || i >= count) g_as_459f80->logger->Report(0x72b, g_file_459f80, 0);
            return (int32_t)items[i];
        }
    }
    return 0;
}
