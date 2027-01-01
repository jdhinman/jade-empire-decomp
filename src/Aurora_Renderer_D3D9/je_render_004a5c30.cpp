// Function: je_render_004a5c30
// Address:  0x004a5c30 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:21:09.541Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5c30
/*
 * Notes:
 * This method converts an internal tick count into a coarser unit. If the mode dword at +0x20 equals 1, the cached tick value at +0x28 is used; otherwise the object queries two stack outputs from fields at +0x08 and +0x0c and keeps the output that lands at [esp+4] after the call. The tick count is then unsigned-divided by 1000 (magic 0x10624DD3, shift 6), by 60 (magic 0x88888889, shift 5), and finally by the unsigned byte at +0x34. The function returns the quotient of that last division. ABI is thiscall, this in ECX, no stack arguments, plain ret, with an 8-byte local frame for the two query outputs. Modders changing the tick rate or the +0x34 divisor directly change the returned unit. Division by the +0x34 byte assumes that byte is never zero. The sibling method at the next address returns the remainder of the same last division instead of the quotient.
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
    unsigned GetUnits();
};
unsigned Obj::GetUnits() {
    unsigned t;
    if (mode == 1) {
        t = cached;
    } else {
        int hi, lo;
        Query(f8, fc, &hi, &lo);
        t = lo;
    }
    return ((t / 1000) / 60) / divv;
}
