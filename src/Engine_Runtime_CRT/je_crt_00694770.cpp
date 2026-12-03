// Function: je_crt_00694770
// Address:  0x00694770 (138 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T15:57:47.721Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694770
/*
 * Notes:
 * Purpose: container range-destroy (shrink-to). Validates the requested new size against m_count: an out-of-range value routes to the engine error reporter (je_game_00654070) with the reporter sub-object at [g_errRoot+8] and a relocated message tag, returning without touching storage. Otherwise it walks elements from m_count-1 down to the requested size inclusive, dispatching on a per-element type byte from the parallel m_types array: type 5 destroys the payload via its no-arg member (je_render_005a1a50, thiscall on the pointer) and releases it with the CRT free (je_crt_006b2306); types 0x10..0x19 forward (kind = type - 0x10, payload) to vtable slot 0x18 (7th declared virtual) of the SlotObj reached through wrapper [m_wrap+0x3b8]; all other type bytes are skipped. Finally m_count is overwritten with the requested size. ABI: __thiscall with this in ECX, one stack argument (ret 4); return value is undefined (no EAX assignment on any path). Edge cases: arg >= m_count reports-and-returns; the type-byte is read as SIGNED char (movsx + two signed compares jl/jg for the 0x10..0x19 window); null payload under type 5 skips destroy and free; loop bound is inclusive of arg (cmp edi,ebp / jge back-edge). Codegen quirks (MSVC .NET 2003 /O2): the error-arg must be spelled as a real struct-pointer dereference (mov eax,ds:g; mov ecx,[eax+8]; push ecx) — a byte-offset cast folded to push <reg> and shifted every scratch-register role in the loop (89.66 -> 100); the byte-offset addressing [edi+edx*1] with running index in EDI plus movsx-scheduled-then-sub 0x10 between the two pushes reproduces the slot-call argument interleave.
 */

#include "je_common.h"

struct Dtor { void destroy(); };
extern "C" void je_free(void *p);
extern "C" void je_err(int32_t a, const void *b);
struct ErrRoot { uint8_t pad00[8]; int32_t f8; };
extern ErrRoot *g_errRoot;
extern const char g_errTag[];

struct SlotObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void evt(int32_t kind, void *p);
};
struct Wrapper {
    uint8_t pad00[0x3b8];
    SlotObj *m_p;
};

struct Ctr {
    int32_t   m_count;
    uint8_t   pad04[8];
    char     *m_types;
    void    **m_ptrs;
    Wrapper  *m_wrap;

    void eraseFrom(int32_t arg);
};

void Ctr::eraseFrom(int32_t arg) {
    if (arg >= m_count) {
        je_err(g_errRoot->f8, g_errTag);
        return;
    }
    for (int32_t i = m_count - 1; i >= arg; --i) {
        char t = m_types[i];
        if (t == 5) {
            void *p = m_ptrs[i];
            if (p != 0) {
                ((Dtor *)p)->destroy();
                je_free(p);
            }
        } else if (t >= 0x10 && t <= 0x19) {
            void *q = m_ptrs[i];
            m_wrap->m_p->evt((int32_t)t - 0x10, q);
        }
    }
    m_count = arg;
}
