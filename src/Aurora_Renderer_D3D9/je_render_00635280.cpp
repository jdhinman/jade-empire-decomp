// Function: je_render_00635280
// Address:  0x00635280 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:33:12.467Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00635280
/*
 * Notes:
 * Purpose: sub_00635280 (VA 0x00635280, 8 bytes in Aurora_Renderer_D3D9.cpp) is a pointer-adjustment tail-call thunk (matching the MSVC multiple-inheritance vtable adjustor pattern, adjustor{68}). It shifts the incoming subobject/interface pointer in ECX backward to the base of the enclosing renderer/D3D9 object and jumps directly to the underlying implementation.
 * Struct Offsets: Subtracts 68 bytes (0x44, encoded as signed imm8 add ecx, 0xffffffbc) from ECX, indicating the secondary base class or embedded sub-interface resides at offset +0x44 within the parent class layout.
 * ABI & Codegen Rationale: Modeling the thunk as __fastcall with a single char* parameter places the pointer in ECX without stack prologue/epilogue (/Oy /O2), and tail-calling target_fn(ptr - 68) triggers MSVC sibling-call optimization into a single jmp <rel> with stack_delta = 0, leaving any caller-pushed stack arguments intact for the target routine.
 * Edge Cases: Callers must pass a non-null pointer to the +0x44 subobject of a constructed parent instance; passing NULL or a standalone pointer underflows by 0x44 bytes prior to entering the target function.
 */

#include "je_common.h"

extern void __fastcall target_fn(void* obj);

void __fastcall sub_00635280(char* ptr) {
    target_fn(ptr - 68);
}
