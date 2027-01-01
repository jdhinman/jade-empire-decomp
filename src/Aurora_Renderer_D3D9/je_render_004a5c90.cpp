// Function: je_render_004a5c90
// Address:  0x004a5c90 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:21:30.266Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5c90
/*
 * Notes:
 * This method computes the same scaled tick value as the neighboring quotient getter, then returns the remainder of the last unsigned division instead of the quotient. If mode at +0x20 is 1, ticks come from the cached dword at +0x28; otherwise a query fills two stack slots from fields at +0x08 and +0x0c and the slot at [esp+4] is used. The tick count is unsigned-divided by 1000 and then by 60, then divided by the byte at +0x34; the remainder of that last division is moved from EDX into EAX as the return value. ABI is thiscall, this in ECX, no stack arguments, plain ret, 8-byte local frame. Modders can treat the pair as quotient/remainder of one shared conversion. The +0x34 divisor must be non-zero. Changing the query output order would swap which stack slot is consumed and break the match even if the arithmetic stayed the same.
 */

struct Obj {
    int f0,f4;
    int f8;
    int fc;
    char pad[0x20-0x10];
    int mode;
    char pad2[0x28-0x24];
    int cached;
    char pad3[0x34-0x2c];
    unsigned char divv;
    void Query(int a, int b, int* o1, int* o2);
    unsigned GetRemain();
};
unsigned Obj::GetRemain() {
    unsigned t;
    if (mode == 1) {
        t = cached;
    } else {
        int hi, lo;
        Query(f8, fc, &hi, &lo);
        t = lo;
    }
    return ((t / 1000) / 60) % divv;
}
