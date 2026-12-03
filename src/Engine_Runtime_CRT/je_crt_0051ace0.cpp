// Function: je_crt_0051ace0
// Address:  0x0051ace0 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T06:34:50.486Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051ace0
/*
 * Notes:
 * Lookup is linear with per-access bounds asserts; the sentinel-global guard lets callers pass an "any" id without matching. The double bounds-check around the return re-reads items[i] rather than caching, matching Troika smartptr-safe idiom; the loop bound is snapshotted (n=count) so concurrent shrinks are tolerated within one scan.
 */

#include "je_common.h"

struct ALogger { void Report(int line, const char *file, int flags); };
struct ASys { uint32_t pad00; uint32_t pad04; ALogger *logger; };
extern ASys *g_as_51ace0;
extern uint32_t g_sent_51ace0;
static const char g_file_51ace0[] = "x";

struct Elem_51ace0 { uint32_t pad00; uint32_t id; };
struct C_51ace0 {
    uint32_t pad00;
    int32_t count;
    uint32_t pad08;
    Elem_51ace0 **items;

    Elem_51ace0 *sub_0051ace0(uint32_t id, uint32_t hint);
};

Elem_51ace0 *C_51ace0::sub_0051ace0(uint32_t hint, uint32_t id)
{
    (void)hint;
    int32_t n = count;
    for (int32_t i = 0; i < n; i = i + 1)
    {
        if (id != g_sent_51ace0)
        {
            if (i < 0 || i >= count) g_as_51ace0->logger->Report(0x72b, g_file_51ace0, 0);
            if (items[i]->id == id)
            {
                if (i < 0 || i >= count) g_as_51ace0->logger->Report(0x72b, g_file_51ace0, 0);
                return items[i];
            }
        }
    }
    return 0;
}
