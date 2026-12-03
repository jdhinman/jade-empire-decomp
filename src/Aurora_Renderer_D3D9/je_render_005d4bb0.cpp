// Function: je_render_005d4bb0
// Address:  0x005d4bb0 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T16:59:19.686Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4bb0
/*
 * Notes:
 * Verified reconstruction (pattern lane, byte global setter). Target is exactly three instructions: load a byte from the incoming cdecl stack slot at esp+0x4, store that byte to a fixed global byte, and return with no stack cleanup. The key constraint is what the function does NOT do: although the original caller might read EAX, this function never materializes a return value, and any C spelling that returns a value makes C2 append a final instruction, either movzx of the stored byte or xor to force zero, both of which break the byte match at 75 percent. Declaring the function void while still reading the stack argument reproduces the load, store, ret triple exactly. Modeling the global as uint8_t fixes both operand widths, esp+0x4 confirms one byte-wide parameter slot under cdecl, and global addresses are masked by the packet so only forms constrain the spelling. Final submission turn reported FULL_TU_MATCH with an empty structural diff; winning blob recorded in the local decomp ledger for the Jade Empire special-edition reconstruction.
 */

extern uint8_t g_byte;
extern "C" void sub_005d4bb0(uint8_t v1)
{
    g_byte = v1;
}
