// Function: je_render_005c7920
// Address:  0x005c7920 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T01:39:35.063Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7920
/*
 * Notes:
 * Je_render helper: takes one stack argument pointing to a 0x40-byte (16-dword) source buffer. The function allocates a 0x40-byte local frame and copies the 16 dwords from the caller's pointer with an inlined rep movsd (esi=source, edi=local at esp+0). It then reads a global state integer; when the state is 0, 1, 2 or 3 it dispatches to a corresponding global interface object (four distinct globals, one per case), loading the object pointer, fetching its first field as a vtable/interface table pointer, and calling entry at offset +0x20 with two __stdcall arguments: the object pointer itself as self and the address of the copied local buffer. State values above 3 (unsigned ja) skip the call and go straight to the epilogue. Because the target function pointer is __stdcall, the callee pops both arguments, leaving the function to add only 0x40 to esp before ret. This pattern is typical of Aurora renderer event/command submission where several subsystem singletons share the same interface layout and slot 8 consumes a fixed 64-byte command packet.
 */

struct Vtbl {
    void* m0;
    void* m1;
    void* m2;
    void* m3;
    void* m4;
    void* m5;
    void* m6;
    void* m7;
    void (__stdcall *m8)(void* self, const void* data);
};

struct Obj {
    Vtbl* vtbl;
};

struct Data {
    int d[16];
};

extern int g_state;
extern Obj* g_obj0;
extern Obj* g_obj1;
extern Obj* g_obj2;
extern Obj* g_obj3;

void sub_005c7920(const void* src)
{
    Data local = *(const Data*)src;
    switch (g_state) {
    case 0:
        g_obj0->vtbl->m8(g_obj0, &local);
        break;
    case 1:
        g_obj1->vtbl->m8(g_obj1, &local);
        break;
    case 2:
        g_obj2->vtbl->m8(g_obj2, &local);
        break;
    case 3:
        g_obj3->vtbl->m8(g_obj3, &local);
        break;
    }
}
