// Function: je_render_0059c050
// Address:  0x0059c050 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:44:42.674Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059c050
/*
 * Notes:
 * Scalar deleting destructor: destroy, then delete when the low flag bit is set. Near-leaf in the D3D9 renderer. No allocation, except the deleting destructors, which call operator delete only when the low flag bit is set. Keep the field offsets. A hook on a deleting destructor must return this in eax.
 */

void __cdecl operator delete(void* p);
struct CObj { ~CObj(); void* Destroy(unsigned int nFlags); };
void* CObj::Destroy(unsigned int nFlags)
{
    this->~CObj();
    if (nFlags & 1)
        operator delete(this);
    return this;
}
