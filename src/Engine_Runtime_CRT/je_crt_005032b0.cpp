// Function: je_crt_005032b0
// Address:  0x005032b0 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:13.354Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005032b0
/*
 * Notes:
 * Purpose: Tears down and empties a BioWare CExoArrayList-style dynamic pointer array (Vec_5032b0) of audio/runtime wrapper objects (Elem_5032b0). For each active element from index 0 to count - 1, it executes an inlined bounds check (reporting line 0x72b via je_res_006531f0 if i < 0 || i >= count), invokes virtual slot 35 (vtable +0x8c) on the element inner interface with arguments (0, 3), calls the element destructor/cleanup helper (je_audio_00501a00), and frees the element via je_crt_006b2306. After the loop, if the backing array pointer is non-null, it frees the array buffer and resets both items and capacity to zero before unconditionally zeroing count.
 * 
 * Struct Offsets & ABI:
 * - Vec_5032b0 (this in ECX via __thiscall, 0 stack args): +0x00 int32_t count, +0x04 uint32_t capacity, +0x08 Elem_5032b0** items.
 * - Elem_5032b0: +0x00 Inner_5032b0* in (vtable slot 35 at +0x8c takes (int32_t, int32_t)).
 * - Global logger singleton: +0x08 ALogger* logger.
 * 
 * Codegen Rationale: Moving `items = 0; capacity = 0;` inside `if (items != 0)` matches the exact CFG edge L38 (je -> L44), leaving `count = 0` as the sole statement in the post-branch merge block. Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-), this causes `pop edi` to be scheduled at L44 right before `mov DWORD PTR [ebx], 0x0; pop ebx; ret`, matching all 47 instructions identically. Marking `free_5032b0` extern "C" avoids SEH frames.
 * 
 * Edge Cases: If count <= 0, the loop and ESI save/restore are bypassed while any pre-allocated items buffer is still freed. If items == NULL, capacity (+0x04) is left untouched and only count (+0x00) is zeroed. Entries and their inner pointers are dereferenced without null checks, so modders must not leave null pointers inside the active [0, count) range.
 */

#include "je_common.h"

struct ALogger { void Report(int line, const char *file, int flags); };
struct ASys { uint32_t pad00; uint32_t pad04; ALogger *logger; };
extern ASys *g_as_5032b0;
static const char g_file_5032b0[] = "x";

struct Inner_5032b0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34();
    virtual void shutdown(int32_t a, int32_t b);
};

struct Elem_5032b0 {
    Inner_5032b0 *in;
    void pre_delete_5032b0();
};

extern "C" void free_5032b0(void *p);

struct Vec_5032b0 {
    int32_t count;
    uint32_t capacity;
    Elem_5032b0 **items;

    void sub_005032b0();
};

void Vec_5032b0::sub_005032b0()
{
    for (int32_t i = 0; i < count; i = i + 1)
    {
        if (i < 0 || i >= count) g_as_5032b0->logger->Report(0x72b, g_file_5032b0, 0);
        Elem_5032b0 *e = items[i];
        e->in->shutdown(0, 3);
        e->pre_delete_5032b0();
        free_5032b0(e);
    }
    if (items != 0)
    {
        free_5032b0(items);
        items = 0;
        capacity = 0;
    }
    count = 0;
}
