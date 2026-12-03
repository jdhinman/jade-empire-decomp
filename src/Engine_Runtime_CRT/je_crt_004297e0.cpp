// Function: je_crt_004297e0
// Address:  0x004297e0 (190 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T05:12:24.184Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004297e0
/*
 * Notes:
 * String→value resolver over 60-byte records (sub-object @+0x10, value @+0x34). Empty-name query short-circuits to 0xffff; null name pointer is legal and reaches every find() — callers likely pass struct-wrapped strings. Hook find at +0x10 to shadow names.
 */

#include "je_common.h"

struct ALogger { void Report(int line, const char *file, int flags); };
struct ASys { uint32_t pad00; uint32_t pad04; ALogger *logger; };
extern ASys *g_as_4297e0;
static const char g_file_4297e0[] = "x";

struct Sub_4297e0 { int32_t find_4297e0(const void *name); };

struct Slot_4297e0 {
    uint8_t pad00[0x10];
    Sub_4297e0 sub;
    uint8_t pad14[0x20];
    int32_t value;
    uint8_t pad38[0x4];
};

struct Cont_4297e0 {
    uint8_t pad00[0x220];
    int32_t count;
    uint32_t pad224;
    Slot_4297e0 *slots;

    int32_t sub_004297e0(const char *const *name);
};

int32_t Cont_4297e0::sub_004297e0(const char *const *name)
{
    if (name[0] != 0 && name[0][0] == 0)
        return 0xffff;
    for (int32_t i = 0; i < *(volatile int32_t *)&count; i = i + 1)
    {
        if (i < 0 || i >= count) g_as_4297e0->logger->Report(0x72b, g_file_4297e0, 0);
        if (slots[i].sub.find_4297e0(name))
        {
            if (i < 0 || i >= count) g_as_4297e0->logger->Report(0x72b, g_file_4297e0, 0);
            return slots[i].value;
        }
    }
    return 0;
}
