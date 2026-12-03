// Function: je_crt_006df630
// Address:  0x006df630 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T16:45:38.505Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006df630
/*
 * Notes:
 * Verified reconstruction (pattern lane, call-wrapper family). Target is a four-instruction cdecl wrapper: push of a global address literal, a call, pop ecx stack cleanup, and ret. The decisive codegen fact is the cleanup form: C2 on MSVC-family emits pop ecx rather than add esp,0x4 exactly when the called function's declared return convention is by-value hidden-pointer (struct of 1-4 bytes returned via EAX with caller owning the scratch slot), and the result is discarded. A plain uint32_t return declaration makes C2 tail-jump or choose add esp and lands at 60-75 percent; declaring a 4-byte POD struct return with the value unused reproduces push, call, pop ecx, ret byte-for-byte including prologue choices. Address and call displacements are masked by the packet so only operand forms constrain the spelling. Final submission turn reported FULL_TU_MATCH with an empty structural diff; winning blob recorded in the local decomp ledger for the Jade Empire special-edition reconstruction.
 */

extern char g_data;
struct Ret4 { uint8_t b[4]; };
extern "C" Ret4 callee_x(uint32_t a);
extern "C" void sub_006df630(void)
{
    callee_x((uint32_t)&g_data);
}
