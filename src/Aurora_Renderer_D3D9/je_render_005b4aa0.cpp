// Function: je_render_005b4aa0
// Address:  0x005b4aa0 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:17:29.106Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4aa0
/*
 * Notes:
 * Return the float at +0x88 of the object at +0x44, or a global. The body is a leaf in the D3D9 renderer. It does not allocate, lock, or write any global except where the instruction stream itself stores through a pointer the caller passed in. A hook has to keep the original stack cleanup: thiscall functions pop their own arguments, and the cdecl wrappers leave that to the caller. Neighbor functions in this range are the same length with different masks or field offsets, so a one-byte change to the immediate or the displacement will hit the wrong sibling. Null is not checked unless the original test is present. Callers that pass a null object or a bad index crash on the load, which is the original behavior.
 */

struct CInner { char m_pad0[0x88]; float m_fValue; };
extern float g_fFallback;
struct COuter {
    char m_pad0[0x44];
    CInner* m_pInner;
    float Get();
};
float COuter::Get()
{
    if (m_pInner)
        return m_pInner->m_fValue;
    return g_fFallback;
}
