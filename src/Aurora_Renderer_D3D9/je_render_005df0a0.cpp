// Function: je_render_005df0a0
// Address:  0x005df0a0 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:18:23.989Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005df0a0
/*
 * Notes:
 * Member call keeps this live so the compare uses lea. Leaf in the D3D9 renderer. No allocation. Keep the original stack cleanup and the field offsets; sibling functions differ only by an immediate or a displacement. Null and range checks exist only where the original test is present.Member call keeps this live so the compare uses lea. Leaf in the D3D9 renderer. No allocation. Keep the original stack cleanup and the field offsets; sibling functions differ only by an immediate or a displacement. Null and range checks exist only where the original test is present.
 */

extern void* g_pCurrent;
struct CNode {
    void Other();
    void Run();
};
void CNode::Run()
{
    if (g_pCurrent == (char*)this - 4)
        return;
    if (g_pCurrent == 0)
        return;
    Other();
}
