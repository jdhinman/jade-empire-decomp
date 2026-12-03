// Function: je_game_00423d30
// Address:  0x00423d30 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T16:58:51.846Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423d30
/*
 * Notes:
 * Verified reconstruction (pattern lane, stdcall two-argument forwarding thunk). Target is five instructions: fetch the incoming stack argument into eax, push a zero immediate, push eax, call a relative target, and return with an immediate four-byte self-cleanup. Two calling-convention facts pin the spelling. First, the four-instruction call body with two pushes and no post-call stack fixup means the CALLEE cleans its own eight bytes, which is stdcall, not cdecl: declaring the callee cdecl makes C2 emit add esp,0x8 followed by ret and caps similarity at 66.67 percent. Second, the wrapper itself ends in ret with a four-byte immediate, so the wrapper is also stdcall with exactly one stack argument; a cdecl wrapper would end in a bare ret. Declaring both sides __stdcall reproduces the entire five-instruction sequence byte-for-byte. Immediate and call displacements are masked by the packet so only operand forms constrain the reconstruction. Final submission turn reported FULL_TU_MATCH with an empty structural diff; winning blob recorded in the local decomp ledger for the Jade Empire special-edition reconstruction.
 */

extern "C" uint32_t __stdcall callee_x(uint32_t a, uint32_t b);
extern "C" uint32_t __stdcall sub_00423d30(uint32_t v1)
{
    return callee_x(v1, 0);
}
