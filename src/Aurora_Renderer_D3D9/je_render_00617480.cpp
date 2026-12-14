// Function: je_render_00617480
// Address:  0x00617480 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:44:34.384Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00617480
/*
 * Notes:
 * Call the helper, sign-extend a global word into offset 0, and return this. Near-leaf in the D3D9 renderer. No allocation, except the deleting destructors, which call operator delete only when the low flag bit is set. Keep the field offsets. A hook on a deleting destructor must return this in eax.
 */

extern short g_nKind;
struct CNode { int m_nKind; void Apply(int n); CNode* Make(int n); };
CNode* CNode::Make(int n)
{
    Apply(n);
    m_nKind = g_nKind;
    return this;
}
