// Function: je_render_005e7a00
// Address:  0x005e7a00 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:29:38.998Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7a00
/*
 * Notes:
 * State test that inverts a virtual predicate owned by a sub-object stored at +0x448. The result is an int rather than a bool because the caller compares it against 0 and 1, so the inversion is part of the contract. The sub-object pointer is loaded directly without a null check, which means this path is only reached when the object is fully initialised. Retargeting +0x448 or changing slot 0x48 are the two levers a mod has here.
 */

struct T {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual bool v18();
};
struct S { char pad[0x448]; T* t; int f(); };
int S::f() { T* p = t; return p->v18() ? 0 : 1; }
