// Function: je_crt_00429a20
// Address:  0x00429a20 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T05:13:10.998Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00429a20
/*
 * Notes:
 * Named-record value writer: pairs with the 004297e0 resolver. Sets value on the FIRST matching slot only (loop continues though — actually value write repeats for all matches? code keeps scanning after hit, so ALL matching slots receive v). Useful cheat hook: bulk-rename/revalue by pattern.
 */

#include "je_common.h"

struct ALogger { void Report(int line, const char *file, int flags); };
struct ASys { uint32_t pad00; uint32_t pad04; ALogger *logger; };
extern ASys *g_as_429a20;
static const char g_file_429a20[] = "x";

struct Sub_429a20 { int32_t find_429a20(const void *name); };

struct Slot_429a20 {
    uint8_t pad00[0x10];
    Sub_429a20 sub;
    uint8_t pad14[0x20];
    int32_t value;
    uint8_t pad38[0x4];
};

struct Cont_429a20 {
    uint8_t pad00[0x220];
    int32_t count;
    uint32_t pad224;
    Slot_429a20 *slots;

    void sub_00429a20(const char *const *name, int32_t v);
};

void Cont_429a20::sub_00429a20(const char *const *name, int32_t v)
{
    if (name[0] != 0 && name[0][0] != 0)
    {
        for (int32_t i = 0; i < *(volatile int32_t *)&count; i = i + 1)
        {
            if (i < 0 || i >= count) g_as_429a20->logger->Report(0x72b, g_file_429a20, 0);
            if (slots[i].sub.find_429a20(name))
            {
                if (i < 0 || i >= count) g_as_429a20->logger->Report(0x72b, g_file_429a20, 0);
                slots[i].value = v;
            }
        }
    }
}
