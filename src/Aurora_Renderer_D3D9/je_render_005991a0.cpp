// Function: je_render_005991a0
// Address:  0x005991a0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:29:39.036Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005991a0
/*
 * Notes:
 * Store the argument at +0xBC unless virtual +0x34 returns true. Near-leaf in the D3D9 renderer. It does not allocate except je_render_00622640, which asks for 12 bytes. Keep the stack cleanup and the field offsets. Neighbor functions use the same body with a different displacement or bit. Null is tested only where the original compare is present.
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
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual unsigned char Locked();
};
struct CHost : CSelf { char m_pad[0xb8]; int m_nValue; void Set(int n); };
void CHost::Set(int n)
{
    if (!Locked())
        m_nValue = n;
}
