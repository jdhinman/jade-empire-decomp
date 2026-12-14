// Function: je_game_004122f0
// Address:  0x004122f0 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:42:53.276Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004122f0
/*
 * Notes:
 * WrapDoubleMathUnary is a thin __cdecl single-precision floating-point wrapper around a double-precision C runtime math function. It accepts a single 32-bit IEEE-754 float parameter fVal at [esp+0x4] and returns the floating-point result in the x87 st(0) register.
 * 
 * The function loads fVal onto the x87 FPU stack via fld DWORD PTR [esp+0x4], allocates 8 bytes of outgoing argument space (sub esp, 0x8), stores the promoted 64-bit double onto the stack via fstp QWORD PTR [esp], invokes CrtUnaryDoubleOp, cleans up the 8-byte double argument (add esp, 0x8), and returns with the result still in st(0).
 * 
 * Under MSVC 7.1 /O2, returning (float)CrtUnaryDoubleOp((double)fVal) omits any redundant rounding store/reload when returning in st(0), producing the exact 6-instruction sequence matching all 19 bytes.
 */

extern "C" double __cdecl CrtUnaryDoubleOp(double dVal);

float __cdecl WrapDoubleMathUnary(float fVal) {
    return (float)CrtUnaryDoubleOp((double)fVal);
}
