// Function: je_render_00647630
// Address:  0x00647630 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:29:38.410Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00647630
/*
 * Notes:
 * Decrement +0x54, call a method on zero, then always notify. Near-leaf in the D3D9 renderer. It does not allocate except je_render_00622640, which asks for 12 bytes. Keep the stack cleanup and the field offsets. Neighbor functions use the same body with a different displacement or bit. Null is tested only where the original compare is present.
 */

struct CTick;
void __cdecl Notify(CTick* p);
struct CTick { char m_pad[0x54]; int m_nCount; void Drain(); void Tick(); };
void CTick::Tick()
{
    m_nCount += -1;
    if (m_nCount == 0)
        Drain();
    Notify(this);
}
