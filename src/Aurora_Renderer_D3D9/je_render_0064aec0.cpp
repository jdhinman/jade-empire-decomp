// Function: je_render_0064aec0
// Address:  0x0064aec0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:09:34.488Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064aec0
/*
 * Notes:
 * This-adjustor thunk at 0x0064AEC0 in Aurora_Renderer_D3D9. ECX arrives as a secondary-base pointer 0x29C bytes past the complete object. The thunk subtracts that displacement by adding 0xFFFFFD64 and jumps to the real method with the adjusted this. There is no stack frame and no ret of its own; control never returns here. Four neighboring 11-byte thunks at 0x0064A530 through 0x0064A560 perform the same 0x29C adjustment with sub ecx,0x29c, which is a different encoding of the same arithmetic. Modders hooking the secondary vtable must keep the 0x29C bias; calling the real method with an unadjusted secondary pointer will read and write the wrong object fields.
 */

struct CRenderIface {
    void Real();
    void Thunk();
};
void CRenderIface::Thunk() {
    ((CRenderIface*)((char*)this - 0x29c))->Real();
}
