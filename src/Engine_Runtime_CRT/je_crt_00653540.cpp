// Function: je_crt_00653540
// Address:  0x00653540 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T15:46:33.610Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653540
/*
 * Notes:
 * Purpose: string-buffer constructor (CRT/allocator family). Initializes the three header fields (data pointer and length to zero, handle field to the old value of a one-shot global that is simultaneously cleared when the init flag equals 1, otherwise to -1), then when the referenced source pointer is non-null computes the C-string length, and if the length is positive and the length+1 byte count fits within the fixed 0x12c0000 arena minus a global watermark, allocates the buffer and copies the string including the terminator. ABI: __thiscall with this in ECX and ONE stack parameter passed by reference (const char *&s, ret 4): C2 pins the reference address in EDI across the malloc call (callee-saved via push edi) and re-dereferences [edi] separately for the strlen base and the copy source, which is why the same load appears twice. Returns this in EAX. Edge cases: null referenced pointer, zero length, and over-arena length all leave m_data/m_len zero while m_h is still assigned; the arena bound compare is SIGNED (cmp ecx,eax / jl) with the constant-minus-watermark expression as the LEFT operand. Codegen quirks (MSVC .NET 2003 /O2 /Oi): strlen() at unknown size expands to the canonical intrinsic scan (xor edx,edx then lea esi,[eax+1] / mov cl,[eax] / cmp cl,dl / jne / sub eax,esi) — a hand-written while(*q)++ loop produces a different peel-the-first-byte form; memcpy at runtime size expands to shr-2 rep movsd plus and-3 rep movsb pairs; the merged m_h store (mov to temp, store after merge) is required to reproduce or eax,0xffffffff + single store instead of a folded immediate (cmp operand order is source-expression order: write bound >= n, not n <= bound).
 */

#include "je_common.h"

extern int32_t  g_initFlag;
extern void    *g_a;
extern uint32_t g_bssUsed;

extern "C" unsigned strlen(const char *);
extern "C" void *memcpy(void *d, const void *s, unsigned n);
extern "C" void *je_crt_malloc(unsigned n);

struct Str {
    char     *m_data;
    uint32_t  m_len;
    int32_t   m_h;

    Str(const char *&s);
};

Str::Str(const char *&s) {
    m_data = 0;
    m_len = 0;
    int32_t h;
    if (g_initFlag == 1) {
        h = (int32_t)g_a;
        g_a = 0;
    } else {
        h = -1;
    }
    m_h = h;
    if (s != 0) {
        unsigned l = strlen(s);
        if ((int32_t)l > 0) {
            unsigned n = l + 1;
            if ((int32_t)(0x12c0000 - (int32_t)g_bssUsed) >= (int32_t)n) {
                m_len = n;
                m_data = (char *)je_crt_malloc(n);
                memcpy(m_data, s, m_len);
            }
        }
    }
}
