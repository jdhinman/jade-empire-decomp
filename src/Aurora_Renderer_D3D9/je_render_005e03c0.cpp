// Function: je_render_005e03c0
// Address:  0x005e03c0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:29:43.284Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e03c0
/*
 * Notes:
 * Copy the ints at +0x2AC and +0x2B0 through two pointers. Near-leaf in the D3D9 renderer. It does not allocate except je_render_00622640, which asks for 12 bytes. Keep the stack cleanup and the field offsets. Neighbor functions use the same body with a different displacement or bit. Null is tested only where the original compare is present.
 */

struct CPair { char m_pad[0x2ac]; int m_nA; int m_nB; void Get(int* pA, int* pB); };
void CPair::Get(int* pA, int* pB)
{
    *pA = m_nA;
    *pB = m_nB;
}
