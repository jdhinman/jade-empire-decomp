// Function: je_render_0059cde0
// Address:  0x0059cde0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:44:43.251Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059cde0
/*
 * Notes:
 * Zero six ints and store 1.0 at +0x14. Near-leaf in the D3D9 renderer. No allocation, except the deleting destructors, which call operator delete only when the low flag bit is set. Keep the field offsets. A hook on a deleting destructor must return this in eax.
 */

struct CCam {
    char m_pad[8];
    int m_8, m_c, m_10;
    float m_14;
    int m_18, m_1c, m_20;
    CCam* Init();
};
CCam* CCam::Init()
{
    m_8 = 0;
    m_c = 0;
    m_10 = 0;
    m_20 = 0;
    m_1c = 0;
    m_18 = 0;
    m_14 = 1.0f;
    return this;
}
