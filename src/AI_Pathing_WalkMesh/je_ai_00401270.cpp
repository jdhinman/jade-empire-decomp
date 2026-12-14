// Function: je_ai_00401270
// Address:  0x00401270 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:09:44.061Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401270
/*
 * Notes:
 * Eight-byte tail-call accessor used by the AI/pathing code. `self` is a struct whose field at +0x5c is a pointer to an object with at least four virtual slots; the function forwards to the 4th slot (offset 0xc) and returns that int result via a tail jmp, so it adds no frame and performs no work of its own. It is effectively `return self->target->vfn3();`. Modders can retarget the call by changing the +0x5c field or the vtable slot; there is no state change and no error path.
 */

extern "C" int __fastcall je_ai_00401270(void* self, void* edx_unused) {
    struct Target {
        virtual void vfn0() = 0;
        virtual void vfn1() = 0;
        virtual void vfn2() = 0;
        virtual int vfn3() = 0;
    };
    struct Self {
        char pad[0x5c];
        Target* target;
    };
    return static_cast<Self*>(self)->target->vfn3();
}
