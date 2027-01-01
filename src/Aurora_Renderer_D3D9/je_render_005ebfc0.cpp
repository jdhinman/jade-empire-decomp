// Function: je_render_005ebfc0
// Address:  0x005ebfc0 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:21:07.914Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ebfc0
/*
 * Notes:
 * Virtual destructor for a small renderer wrapper with a vtable at +0 and an owned heap pointer at +4. After installing the SEH frame and writing the derived vtable, the body loads the pointer, skips the free when it is null, otherwise releases it through the CRT deallocator. The empty base destructor is inlined as a final base vtable store. ABI is thiscall, this in ECX, no stack arguments, plain ret. The pointer is not cleared after free, so a second destruction would double-free. Modders replacing the allocator must keep the +4 field and the null check. This listing matches the neighboring destructor in instruction shape; the classes are distinct types that share the same teardown pattern.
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
