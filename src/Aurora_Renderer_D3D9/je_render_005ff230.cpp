// Function: je_render_005ff230
// Address:  0x005ff230 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:22:18.656Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff230
/*
 * Notes:
 * This tiny Aurora_Renderer_D3D9 helper is a flag-setter entry point: it takes no arguments, touches no registers, and stores the constant 1 into a single WORD-sized global flag (the neighboring entry point at the next address stores 0 into the same word, forming a set/clear pair for one renderer state flag). The plain ret with no stack cleanup confirms a zero-argument __cdecl free function, not a __thiscall method: ECX is never read and no stack argument slot exists. The WORD store width is the type discriminator: an int global would emit a DWORD store, a bool/char would emit a BYTE store, so the flag storage must be a short (16-bit) object. Declaring the flag as an extern short makes MSVC 7.1 emit exactly one relocation-bearing WORD store to ds:<addr> followed by ret, which is the entire target body. Semantically callers such as je_render_0064b6f0 invoke this to raise the flag before subsequent renderer work and rely on the sibling entry point to lower it; the function has no observable behavior besides that one store, so it is safe to call repeatedly and is idempotent.
 */

extern short g_flagWord;

void SetFlagWord()
{
    g_flagWord = 1;
}
