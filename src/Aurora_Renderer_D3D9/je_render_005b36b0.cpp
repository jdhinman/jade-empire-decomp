// Function: je_render_005b36b0
// Address:  0x005b36b0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:45:11.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b36b0
/*
 * Notes:
 * Scalar deleting destructor: run the destructor, then operator delete when the low flag bit is set. The flag is the hidden second argument MSVC passes to a deleting destructor. Bit 0 means delete the memory. The function returns this. Do not remove the destructor call; the body lives in the direct call before the flag test.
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
