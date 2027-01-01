// Function: je_render_006165e0
// Address:  0x006165e0 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:35:30.250Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006165e0
/*
 * Notes:
 * This constructor initializes six consecutive 12-byte vector slots covering offsets +0x00 through +0x47 and then clears the dword at +0x48. Each vector is zeroed in y, z, x order, which is the store schedule produced by the member constructor. The SEH frame exists because each member has a non-trivial destructor and a constructor that the compiler treated as potentially throwing before Reserve(0) folded away. There are no stack arguments and the function returns with a plain ret; EAX still holds this on exit. Modders editing these slots should preserve the 0x4c-byte layout and the six destructor-bearing members, otherwise the unwind frame and constructor size will drift.
 */

struct Vec3_006165e0 {
    int x, y, z;
    void Allocate(int n);
    void Reserve(int n) {
        if (n > x) {
            Allocate(n);
        }
    }
    Vec3_006165e0() {
        y = 0;
        z = 0;
        x = 0;
        Reserve(0);
    }
    ~Vec3_006165e0();
};
struct Obj006165e0 {
    Vec3_006165e0 a, b, c, d, e, f;
    int extra;
    Obj006165e0();
};
Obj006165e0::Obj006165e0() {
    extra = 0;
}
