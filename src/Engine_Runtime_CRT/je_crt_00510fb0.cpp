// Function: je_crt_00510fb0
// Address:  0x00510fb0 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:22:18.240Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00510fb0
/*
 * Notes:
 * Compacting array removal: deletes slot idx by shifting all later 16-byte entries down one; count is decremented first so the tail entry is logically dead. Hooking intercepts every removal (leak/undeploy paths). Asserts are non-fatal report-and-continue; entries are plain 16-byte value structs (vectors/transforms), copied by value so aliases elsewhere stay intact.
 */

#include "je_common.h"

struct ALogger { void Report(int line, const char *file, int flags); };
struct ASys { uint32_t pad00; uint32_t pad04; ALogger *logger; };
extern ASys *g_as_510fb0;
static const char g_file_510fb0[] = "x";

struct Ent_510fb0 { uint32_t d0; uint32_t d1; uint32_t d2; uint32_t d3; };

struct Cont_510fb0 {
    int32_t count;
    uint32_t pad04;
    Ent_510fb0 *items;

    void sub_00510fb0(int32_t idx);
};

void Cont_510fb0::sub_00510fb0(int32_t idx)
{
    if (idx < 0 || idx >= count) g_as_510fb0->logger->Report(0x7ee, g_file_510fb0, 0);
    count = count - 1;
    if (idx < count)
    {
        do
        {
            items[idx] = items[idx + 1];
            idx = idx + 1;
        } while (idx < count);
    }
    if (count < 0) g_as_510fb0->logger->Report(0x7f5, g_file_510fb0, 0);
}
