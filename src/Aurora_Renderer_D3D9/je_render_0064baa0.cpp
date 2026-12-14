// Function: je_render_0064baa0
// Address:  0x0064baa0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:29:40.790Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064baa0
/*
 * Notes:
 * Virtual +0x10 with the three ints at +4, +8, and +0xC of the argument. Near-leaf in the D3D9 renderer. It does not allocate except je_render_00622640, which asks for 12 bytes. Keep the stack cleanup and the field offsets. Neighbor functions use the same body with a different displacement or bit. Null is tested only where the original compare is present.
 */

struct CSelf {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void Dispatch(int a, int b, int c);
};
struct CArg { char m_pad[4]; int m_a, m_b, m_c; };
struct CHost : CSelf { void Run(CArg* p); };
void CHost::Run(CArg* p)
{
    Dispatch(p->m_a, p->m_b, p->m_c);
}
