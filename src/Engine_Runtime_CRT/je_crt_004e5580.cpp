// Function: je_crt_004e5580
// Address:  0x004e5580 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:25.045Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e5580
/*
 * Notes:
 * sub_004e5580 is the MSVC-generated scalar/vector deleting destructor thunk for a 92-byte (0x5c) class whose destructor is sub_004e5260. Using __thiscall (this in ECX, 4-byte stack argument flags cleaned via ret 0x4), bit 1 (0x2) selects vector destruction: it reads the element count stored in the 4-byte array cookie at [this - 4], invokes __ehvec_dtor (0x006b2816, __stdcall) with this, sizeof(Obj)=0x5c, count, and &Obj::dtor, then optionally calls operator delete (0x006b2306, __cdecl) on the allocation base (this - 4) when bit 0 (0x1) is set, returning the base pointer. When bit 1 is clear, it invokes the scalar destructor (0x004e5260) directly on this, optionally frees this via operator delete when bit 0 is set, and returns this. Edge cases: passing flags & 2 without an array cookie header at [this - 4] causes out-of-bounds read/free; clearing bit 1 with bit 0 set frees this directly without adjusting -4.
 */

#include "je_common.h"

struct Obj;
typedef void (Obj::*DtorPtr)();
extern void __stdcall ehvec_dtor(void* ptr, uint32_t size, uint32_t count, DtorPtr dtor);
extern void op_delete(void* ptr);

struct Obj {
    uint8_t pad[0x5c];
    void dtor();
    void* sub_004e5580(uint32_t flags);
};

void* Obj::sub_004e5580(uint32_t flags) {
    if (flags & 2) {
        uint32_t* base = (uint32_t*)((char*)this - 4);
        ehvec_dtor(this, sizeof(Obj), *base, &Obj::dtor);
        if (flags & 1) {
            op_delete(base);
        }
        return base;
    } else {
        this->dtor();
        if (flags & 1) {
            op_delete(this);
        }
        return this;
    }
}
