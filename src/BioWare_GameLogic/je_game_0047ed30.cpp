// Function: je_game_0047ed30
// Address:  0x0047ed30 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T01:39:01.085Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047ed30
/*
 * Notes:
 * Recovered behavior: sub_0047ed30 is a ten-byte __stdcall wrapper with two incoming 32-bit stack argument slots. It does not read or modify those arguments, does not rely on incoming register state, calls je_audio_00501930 exactly once, discards the callee result, returns constant integer zero in EAX, and uses ret 0x8 to clean eight bytes of caller-pushed arguments. No data accesses, struct fields, field offsets, or struct layouts are established by this function; the only recovered side effect is whatever je_audio_00501930 does internally. The source-level purpose beyond this observable wrapper behavior is not recoverable from the target body. The emitted idiom is a direct call followed by xor eax,eax and callee-cleaned __stdcall return because MSVC 7.1 needs no prologue, locals, saved registers, or argument marshalling for this body.
 */

extern "C" void je_audio_00501930();

int __stdcall sub_0047ed30(int arg0, int arg1) {
    je_audio_00501930();
    return 0;
}
