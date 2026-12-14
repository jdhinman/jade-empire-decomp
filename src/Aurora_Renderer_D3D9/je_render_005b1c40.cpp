// Function: je_render_005b1c40
// Address:  0x005b1c40 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:29:42.675Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b1c40
/*
 * Notes:
 * If the object pointer is set, call the embedded object at +0xB8 with a this-slot. Near-leaf in the D3D9 renderer. It does not allocate except je_render_00622640, which asks for 12 bytes. Keep the stack cleanup and the field offsets. Neighbor functions use the same body with a different displacement or bit. Null is tested only where the original compare is present.
 */

struct CHost;
struct CInner { void Method(CHost** pp); };
struct CObj { char m_pad[0xb8]; CInner m_inner; };
struct CHost { CObj* m_pObj; void Run(); };
void CHost::Run()
{
    if (m_pObj)
    {
        CHost* pSelf = this;
        m_pObj->m_inner.Method(&pSelf);
    }
}
