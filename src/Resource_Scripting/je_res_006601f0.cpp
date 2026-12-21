// Function: je_res_006601f0
// Address:  0x006601f0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T00:06:51.230Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006601f0
/*
 * Notes:
 * Small __thiscall initialization method (20 bytes) for a resource-scripting helper object. ECX carries the incoming this pointer; the method preserves it in ESI across a call to the base or helper initializer at 0x00654d20, then clears two 32-bit member fields at offsets 0x10 and 0x14 via XOR EAX,EAX and MOV [ESI+0x10/0x14],EAX. It returns the this pointer in EAX, which lets callers use the constructed object directly. The Base::init forward declaration exists solely so the compiler emits a plain thiscall call with this already in ECX; no stack frame or local state is needed.
 */

struct Base {
    void init();
};

struct Foo {
    char pad[0x10];
    int a;
    int b;
    Foo* ctor();
};

Foo* Foo::ctor() {
    reinterpret_cast<Base*>(this)->init();
    a = 0;
    b = 0;
    return this;
}
