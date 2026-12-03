// Function: je_crt_004527c0
// Address:  0x004527c0 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:13:58.234Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004527c0
/*
 * Notes:
 * Element finder: walks the container, asks each element candidate sub-object (+0x18) whether it matches the query value, returns the first hit. Hooking the predicate intercepts membership resolution for every caller (engine lookups by key); replacing the return with a different element transparently redirects those lookups. Bounds checks are non-fatal engine asserts (report-and-continue), so a mod that grows/shrinks count mid-walk stays memory-safe by design. First 129-512B function of the small band matched.
 */

#include "je_common.h"

struct ALogger { void Report(int line, const char *file, int flags); };
struct ASys { uint32_t pad00; uint32_t pad04; ALogger *logger; };
extern ASys *g_as_4527c0;
static const char g_file_4527c0[] = "x";

struct Sub_4527c0 { int32_t pred_4527c0(int32_t v); };

struct Elem_4527c0 {
    uint8_t pad00[0x18];
    Sub_4527c0 sub;
};

struct Cont_4527c0 {
    int32_t count;
    uint32_t pad04;
    Elem_4527c0 **items;

    int32_t sub_004527c0(int32_t v);
};

int32_t Cont_4527c0::sub_004527c0(int32_t v)
{
    for (int32_t i = 0; i < count; i = i + 1)
    {
        if (i < 0 || i >= count) g_as_4527c0->logger->Report(0x72b, g_file_4527c0, 0);
        if (items[i]->sub.pred_4527c0(v))
        {
            if (i < 0 || i >= count) g_as_4527c0->logger->Report(0x72b, g_file_4527c0, 0);
            return (int32_t)items[i];
        }
    }
    return 0;
}
