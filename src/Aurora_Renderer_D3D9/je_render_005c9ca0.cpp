// Function: je_render_005c9ca0
// Address:  0x005c9ca0 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:33:27.248Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9ca0
/*
 * Notes:
 * This is a COM/Aurora-style interface call rather than a C++ virtual call: the object pointer lives in a global, its first dword is the vtable, and `this` is passed on the stack as an explicit argument. Slot 57 (byte offset 0xe4) receives the object address plus two small constants, which look like a command id 0x23 and a count or enable flag of 3. Replacing the global pointer swaps which interface implementation the whole renderer talks to, which makes it a powerful hook for intercepting device commands.
 */

struct Obj;
struct Vtbl {
    void (__stdcall* m0)(Obj*);
    void (__stdcall* m1)(Obj*);
    void (__stdcall* m2)(Obj*);
    void (__stdcall* m3)(Obj*);
    void (__stdcall* m4)(Obj*);
    void (__stdcall* m5)(Obj*);
    void (__stdcall* m6)(Obj*);
    void (__stdcall* m7)(Obj*);
    void (__stdcall* m8)(Obj*);
    void (__stdcall* m9)(Obj*);
    void (__stdcall* m10)(Obj*);
    void (__stdcall* m11)(Obj*);
    void (__stdcall* m12)(Obj*);
    void (__stdcall* m13)(Obj*);
    void (__stdcall* m14)(Obj*);
    void (__stdcall* m15)(Obj*);
    void (__stdcall* m16)(Obj*);
    void (__stdcall* m17)(Obj*);
    void (__stdcall* m18)(Obj*);
    void (__stdcall* m19)(Obj*);
    void (__stdcall* m20)(Obj*);
    void (__stdcall* m21)(Obj*);
    void (__stdcall* m22)(Obj*);
    void (__stdcall* m23)(Obj*);
    void (__stdcall* m24)(Obj*);
    void (__stdcall* m25)(Obj*);
    void (__stdcall* m26)(Obj*);
    void (__stdcall* m27)(Obj*);
    void (__stdcall* m28)(Obj*);
    void (__stdcall* m29)(Obj*);
    void (__stdcall* m30)(Obj*);
    void (__stdcall* m31)(Obj*);
    void (__stdcall* m32)(Obj*);
    void (__stdcall* m33)(Obj*);
    void (__stdcall* m34)(Obj*);
    void (__stdcall* m35)(Obj*);
    void (__stdcall* m36)(Obj*);
    void (__stdcall* m37)(Obj*);
    void (__stdcall* m38)(Obj*);
    void (__stdcall* m39)(Obj*);
    void (__stdcall* m40)(Obj*);
    void (__stdcall* m41)(Obj*);
    void (__stdcall* m42)(Obj*);
    void (__stdcall* m43)(Obj*);
    void (__stdcall* m44)(Obj*);
    void (__stdcall* m45)(Obj*);
    void (__stdcall* m46)(Obj*);
    void (__stdcall* m47)(Obj*);
    void (__stdcall* m48)(Obj*);
    void (__stdcall* m49)(Obj*);
    void (__stdcall* m50)(Obj*);
    void (__stdcall* m51)(Obj*);
    void (__stdcall* m52)(Obj*);
    void (__stdcall* m53)(Obj*);
    void (__stdcall* m54)(Obj*);
    void (__stdcall* m55)(Obj*);
    void (__stdcall* m56)(Obj*);
    void (__stdcall* m57)(Obj* self, int a, int b);
};
struct Obj { Vtbl* vt; };
extern Obj* g_ptr;
void Call(void) { g_ptr->vt->m57(g_ptr, 0x23, 3); }
