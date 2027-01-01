// Function: je_anim_004a7e20
// Address:  0x004a7e20 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:15:29.570Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a7e20
/*
 * Notes:
 * Animation_Skeleton helper at 0x004A7E20: thiscall with three stack arguments, callee cleanup ret 0xc. It asks the object for its dialog/component pointer through vtable slot +0x7c. If that pointer is null the function returns 0. If it is non-null the same getter is invoked again and the returned object receives a thiscall method with the original three arguments; that method's EAX result is returned to the caller. Callers include the placeable event handler at 0x004ABA50 and two CRT/anim sites, so this is a guarded dispatch into the dialog component rather than a raw getter. Modders hooking slot +0x7c must keep both the null-check call and the second fetch, because the binary does not reuse the first returned pointer. The three arguments are opaque 32-bit values forwarded unchanged. A null component is a hard skip with no side effects. Because the getter is virtual, derived animation objects can substitute a different component type as long as the follow-up method still accepts three dwords and returns an int in EAX.
 */

struct CDlgObj {
    int Method(int a, int b, int c);
};

struct CGameObj {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual void d28(); virtual void d29(); virtual void d30();
    virtual CDlgObj* GetDialog();
    int RunDialog(int a, int b, int c);
};

int CGameObj::RunDialog(int a, int b, int c)
{
    if (GetDialog() != 0)
        return GetDialog()->Method(a, b, c);
    return 0;
}
