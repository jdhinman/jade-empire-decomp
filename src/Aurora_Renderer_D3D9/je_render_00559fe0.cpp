// Function: je_render_00559fe0
// Address:  0x00559fe0 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:29:46.340Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00559fe0
/*
 * Notes:
 * Null-check this, then call the object at +0xD4 with the int at +0x170 plus one. Near-leaf in the D3D9 renderer. It does not allocate except je_render_00622640, which asks for 12 bytes. Keep the stack cleanup and the field offsets. Neighbor functions use the same body with a different displacement or bit. Null is tested only where the original compare is present.
 */

struct CInner { char m_pad[0x9c]; void Method(int n, int nZero); };
struct CHost {
    char m_pad[0xd4];
    CInner m_inner;
    int m_nCount;
    void Run();
};
void CHost::Run()
{
    if (this == 0)
        return;
    m_inner.Method(m_nCount + 1, 0);
}
