// Function: je_render_00559fc0
// Address:  0x00559fc0 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:09:52.286Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00559fc0
/*
 * Notes:
 * Run forwards its integer argument plus a constant 0 into the method of the object embedded at +0xD4. The add to ecx is the this adjustment, so the callee is a member of the embedded object, not a pointer load. The callee pops both arguments. The function is a leaf in the D3D9 renderer and does not allocate. A hook should preserve ecx for thiscall forms and the exact stack arguments, because several neighbors are the same length and a mismatched ret will desync the caller.
 */

struct CInner { void Method(int n, int nZero); };
struct COuter {
    char m_pad0[0xd4];
    CInner m_inner;
    void Run(int n);
};
void COuter::Run(int n)
{
    m_inner.Method(n, 0);
}
