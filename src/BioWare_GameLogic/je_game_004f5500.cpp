// Function: je_game_004f5500
// Address:  0x004f5500 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-22T13:42:38.038Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5500
/*
 * Notes:
 * This routine is a shutdown/reset member on an object that holds a pointer at offset +4 to a polymorphic child object and a vtable pointer at offset +0. It loads the child pointer first, installs the class vtable pointer into the own object, then if the child pointer is non-null it invokes the child's first virtual method (slot 0) with argument 1, which is the typical scalar-deleting-destructor call form, and finally clears the child pointer to null. Both the non-null and null paths converge on the null store, so the compiler tests the child pointer once and branches over the virtual call. The method is __thiscall with this arriving in ECX, zero stack parameters, and returns with a plain ret; EAX is left holding the loaded child vtable pointer after the call. The configuration is an MSVC .NET 2003 full-TU build with /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope; the exact scheduling puts the vtable store after the test and keeps a single branch.
 */

struct Inner {
    virtual void Release(int flag);
};

struct Outer {
    void* m_vptr;
    Inner* m_inner;
    void Reset();
};

extern int g_outer_vtable;

void Outer::Reset() {
    Inner* p = m_inner;
    m_vptr = &g_outer_vtable;
    if (p != 0) {
        p->Release(1);
    }
    m_inner = 0;
}
