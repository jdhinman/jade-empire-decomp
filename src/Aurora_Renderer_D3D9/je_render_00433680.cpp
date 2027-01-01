// Function: je_render_00433680
// Address:  0x00433680 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:14:49.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00433680
/*
 * Notes:
 * Aurora_Renderer_D3D9 trampoline at VA 0x00433680, 5 bytes, single jmp rel32. No frame, no argument shuffle, no return adjustment. It forwards execution to another renderer routine whose address is a relocation. Replacing the target retargets every caller of this stub. Because the packet masks the branch destination, the C++ spelling only needs to remain a pure tail call so the compiler keeps the one-instruction jmp.
 */

extern "C" void callee_00433680(void);
extern "C" void sub_00433680(void)
{
    callee_00433680();
}
