// Function: je_crt_004298a0
// Address:  0x004298a0 (190 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T05:27:05.068Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004298a0
#include "je_common.h"

struct ALogger { void Report(int line, const char *file, int flags); };
struct ASys { uint32_t pad00; uint32_t pad04; ALogger *logger; };
extern ASys *g_as_4298a0;
static const char g_file_4298a0[] = "x";

struct Sub_4298a0 { int32_t find_4298a0(const void *name); };

struct Slot_4298a0 {
    uint8_t pad00[0x10];
    Sub_4298a0 sub;
    uint8_t pad14[0x20];
    int32_t value;
    int32_t value2;
};

struct Cont_4298a0 {
    uint8_t pad00[0x220];
    int32_t count;
    uint32_t pad224;
    Slot_4298a0 *slots;

    int32_t sub_004298a0(const char *const *name);
};

int32_t Cont_4298a0::sub_004298a0(const char *const *name)
{
    if (name[0] != 0 && name[0][0] == 0)
        return 0xffff;
    int32_t i = 0;
    bool hit = false;
    for (; i < *(volatile int32_t *)&count; i = i + 1)
    {
        if (i < 0 || i >= count) g_as_4298a0->logger->Report(0x72b, g_file_4298a0, 0);
        if (slots[i].sub.find_4298a0(name))
        {
            hit = true;
            break;
        }
    }
    if (!hit)
        return 0;
    if (i < 0 || i >= count) g_as_4298a0->logger->Report(0x72b, g_file_4298a0, 0);
    return slots[i].value2;
}
