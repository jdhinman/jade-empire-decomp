// Function: je_render_005ebe30
// Address:  0x005ebe30 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:21:06.681Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ebe30
/*
 * Notes:
 * Virtual destructor for a small renderer wrapper with a vtable at +0 and an owned heap pointer at +4. The body null-checks the pointer and releases it through the CRT deallocator. Because the base destructor is empty, MSVC inlines the base vtable restore at the end instead of emitting a base destructor call. The SEH frame covers the free call at EH state 0. ABI is thiscall, this in ECX, no stack arguments, plain ret. this is saved for unwind funclets. Modders must not double-free this pointer: the destructor does not null the slot after free. A null pointer skips the free. The sibling function at the nearby address has the same shape with a different vtable immediate. Changing the pointer offset from +4 would break both the load and any constructor that stored the allocation there.
 */

void __cdecl je_free(void* p);
struct Base {
    virtual ~Base() {}
};
struct Derived : Base {
    void* ptr;
    virtual ~Derived();
};
Derived::~Derived() {
    if (ptr) je_free(ptr);
}
