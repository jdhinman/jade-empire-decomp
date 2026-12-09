// Function: je_ai_00477080
// Address:  0x00477080 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:39:32.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00477080
/*
 * Notes:
 * Purpose: array-teardown method in the AI/WalkMesh TU — deletes member +0x8 first, then reloads the head pointer (the delete may clobber), guards head and head->f4, and tears down a vector-style heap block: the element array lives at +4 bytes past its count cookie (cookie = [arr-4] holding the element count), so __ehvec_dtor (je_crt_006b2816, stdcall: ptr, 0x10 element size, count, dtor fnptr) runs on the ARRAY base while the cookie block (arr-4) is freed separately via operator delete. Then head->f8 is nulled and head deleted. Calling convention: member thiscall 0 stack args plain ret; all three frees are cdecl operator delete; ehvec_dtor is __stdcall (pops its 4 args). Codegen (MSVC .NET 2003 /O2): the this-pin (push esi) is deliberately clobbered by the head reload after the first delete, and the cookie pointer is materialized in EDI (lea edi,[eax-4]) for the deferred delete while EAX stays the ehvec first arg. Edge invariants: cookie word is read as the count argument directly (not double-dereferenced); element size literal 0x10; null head or null f4 skips the whole vector teardown but still nulls f8? no — f8 zeroing happens only inside the head guard. Landed 100% on attempt 3 (v1 cookie double-deref + layout, v2 arg1=arr fixes).
 */

#include "je_common.h"
extern "C" {
void __cdecl je_crt_006b2306(void *p);
void __stdcall je_crt_006b2816(void *ptr, uint32_t size, int32_t count, void (__fastcall *dtor)(void*));
void __fastcall g_dtor77(void *self);
}
struct E77 {
    unsigned char pad00[0x4];
    void *f4;
    void *f8;
};
struct H77 {
    E77 *head;
    unsigned char pad04[0x4];
    void *m8;
    void f();
};
void H77::f() {
    je_crt_006b2306(m8);
    E77 *h = head;
    if (h != 0) {
        void *arr = h->f4;
        if (arr != 0) {
            void *base = (char *)arr - 4;
            je_crt_006b2816(arr, 0x10, *(int32_t *)base, g_dtor77);
            je_crt_006b2306(base);
        }
        h->f8 = 0;
        je_crt_006b2306(h);
    }
}
