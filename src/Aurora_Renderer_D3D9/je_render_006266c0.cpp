// Function: je_render_006266c0
// Address:  0x006266c0 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:29:37.788Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006266c0
/*
 * Notes:
 * Call the helper, store a vtable at offset 0, and return this. Near-leaf in the D3D9 renderer. It does not allocate except je_render_00622640, which asks for 12 bytes. Keep the stack cleanup and the field offsets. Neighbor functions use the same body with a different displacement or bit. Null is tested only where the original compare is present.
 */

extern int g_vt;
struct CNode { int* m_pVt; void Apply(int n); CNode* Make(int n); };
CNode* CNode::Make(int n)
{
    Apply(n);
    m_pVt = &g_vt;
    return this;
}
