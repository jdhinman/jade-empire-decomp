// Function: je_render_005d4bf0
// Address:  0x005d4bf0 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T16:58:20.133Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4bf0
/*
 * Notes:
 * Verified reconstruction (pattern lane, global setter with implicit return). Target is three instructions: fetch the incoming stack argument into eax, store it to a fixed global, and return. The subtle part is the value of EAX on return: the function does return a value in the ABI sense, and the compiler reloaded the just-stored global into eax before ret rather than returning a constant. A body that assigns the argument to the global and returns a literal zero makes C2 append xor eax,eax, costing one instruction line and dropping similarity to 75 percent; a body that returns the global directly reproduces the mov eax,DWORD PTR ds:reload byte-for-byte with no extra materialization. The global is modeled as an external uint32_t and the argument arrives via cdecl stack since the target reads esp+0x4. Final submission turn reported FULL_TU_MATCH with an empty structural diff; winning blob recorded in the local decomp ledger for the Jade Empire special-edition reconstruction.
 */

extern uint32_t g_val;
extern "C" uint32_t sub_005d4bf0(uint32_t v1)
{
    g_val = v1;
    return g_val;
}
