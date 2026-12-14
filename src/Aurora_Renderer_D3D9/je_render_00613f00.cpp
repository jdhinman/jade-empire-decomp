// Function: je_render_00613f00
// Address:  0x00613f00 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:29:45.075Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613f00
/*
 * Notes:
 * Call virtual +0x24 and then virtual +0x28 with the same argument. Near-leaf in the D3D9 renderer. It does not allocate except je_render_00622640, which asks for 12 bytes. Keep the stack cleanup and the field offsets. Neighbor functions use the same body with a different displacement or bit. Null is tested only where the original compare is present.
 */

struct CSelf {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void First(int n);
    virtual void Second(int n);
    void Run(int n);
};
void CSelf::Run(int n)
{
    First(n);
    Second(n);
}
