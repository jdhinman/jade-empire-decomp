// Function: je_render_0059d120
// Address:  0x0059d120 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:06:34.075Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d120
/*
 * Notes:
 * CFlagObj::Ready returns the object itself when every bit in mask 0x05 is set in the byte at offset 0, and returns null otherwise. The compiler turns the test into a branchless sequence: and the byte with the mask, subtract the mask, neg, sbb, not, then and with ecx. That yields ecx when the masked byte equals the mask, and zero when any required bit is clear. Extra bits outside the mask are ignored. The byte is a renderer state or capability field, not a pointer. Callers use the returned pointer as a boolean-and-object: null means not ready. Setting only part of the mask, for example one of the bits but not the others, still returns null. The mask is an immediate in the function, so each of these tiny functions is a different required bit combination on the same kind of object.
 */

struct CFlagObj {
    unsigned char m_nFlags;
    CFlagObj* Ready();
};

CFlagObj* CFlagObj::Ready()
{
    return ((m_nFlags & 0x05) == 0x05) ? this : 0;
}
