// Function: je_crt_0055a830
// Address:  0x0055a830 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:53:03.476Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055a830
/*
 * Notes:
 * Compacting removal with per-element relocation hook (out-param form suggests the mover may reroute into the temp): mods intercepting slide_from observe every element shift during list compaction.
 */

#include "je_common.h"

struct ALogger { void Report(int line, const char *file, int flags); };
struct ASys { uint32_t pad00; uint32_t pad04; ALogger *logger; };
extern ASys *g_as_55a830;
static const char g_file_55a830[] = "x";

struct Ent_55a830 {
    uint32_t d0;
    uint32_t d1;
    uint32_t d2;
    uint32_t d3;

    void slide_from(struct Ent_55a830 *out, const struct Ent_55a830 *src);
};

struct Cont_55a830 {
    int32_t count;
    uint32_t pad04;
    Ent_55a830 *items;

    void sub_0055a830(int32_t idx);
};

void Cont_55a830::sub_0055a830(int32_t idx)
{
    if (idx < 0 || idx >= count) g_as_55a830->logger->Report(0x7ee, g_file_55a830, 0);
    count = count - 1;
    if (idx < count)
    {
        Ent_55a830 tmp;
        do
        {
            items[idx].slide_from(&tmp, &items[idx + 1]);
            idx = idx + 1;
        } while (idx < count);
    }
    if (count < 0) g_as_55a830->logger->Report(0x7f5, g_file_55a830, 0);
}
