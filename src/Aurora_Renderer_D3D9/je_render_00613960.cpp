// Function: je_render_00613960
// Address:  0x00613960 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:13.795Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613960
/*
 * Notes:
 * Call the helper with the second argument when both the object's first field and the argument are set. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

struct CObj { void* m_pData; };
void __cdecl Use(void* p);
void __cdecl Run(CObj* pObj, void* pArg)
{
    if (pObj->m_pData && pArg)
        Use(pArg);
}
