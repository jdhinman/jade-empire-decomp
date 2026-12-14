// Function: je_render_00599690
// Address:  0x00599690 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:07.956Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599690
/*
 * Notes:
 * Decrement the count at +4 and call virtual 0 with 1 when it drops to zero or below. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

struct CObj {
    virtual void Destroy(int n);
    int m_nRefs;
};
void __cdecl Release(CObj* pObj)
{
    if (!pObj)
        return;
    pObj->m_nRefs += -1;
    if (pObj->m_nRefs <= 0)
        pObj->Destroy(1);
}
