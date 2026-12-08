// Function: je_game_004979b0
// Address:  0x004979b0 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:46:19.313Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004979b0
/*
 * Notes:
 * Jade Empire BioWare_GameLogic helper (VA 0x004979b0, 62 B). __stdcall free function with two unused int params (stack cleanup 8). Reads a global engine object pointer, dereferences field at offset 0x9c to obtain a sub-object, then calls its __thiscall method passing the address of a 4-byte stack slot. Semantics: if that method reports failure (returns 0) the function returns -100 (0xffffff9c, likely an error sentinel); on success it inspects the out-value written into the stack slot and dispatches to one of two renderer helpers (je_render_005d4b60 when nonzero, je_render_005d4b70 when zero), then returns 0. The stack slot is allocated with push ecx (no frame pointer under /Oy) and its address is taken via lea edx,[esp]. Calling convention note: the callee method is __thiscall (this in ECX, one pointer arg on stack); the two outer params are __stdcall-cleaned but unused in this body. Useful for modders hooking the success/failure branch or the render dispatch.
 */

// Global object pointer (verifier masks ds:<addr>)
extern void* g_global;

struct Obj {
    int method(void* out); // __thiscall: this=ECX, out on stack
};

extern void render_a(); // je_render_005d4b60
extern void render_b(); // je_render_005d4b70

int __stdcall func(int a, int b) {
    int local;
    Obj* o = *(Obj**)((char*)g_global + 0x9c);
    if (o->method(&local) == 0) {
        return -100; // 0xffffff9c
    }
    if (local != 0) {
        render_a();
        return 0;
    }
    render_b();
    return 0;
}
