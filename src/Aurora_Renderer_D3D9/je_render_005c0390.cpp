// Function: je_render_005c0390
// Address:  0x005c0390 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:34:59.572Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0390
/*
 * Notes:
 * RoundFloatToStep (Aurora_Renderer_D3D9.cpp, VA 0x005c0390, 33 bytes) snaps/rounds a single-precision floating-point value to the nearest multiple of a given step size `fStep` using `floor(fValue / fStep + 0.5f) * fStep`.
 * 
 * Role & Subsystem:
 * Part of the Aurora Direct3D 9 math and quantization utilities (`Aurora_Renderer_D3D9.cpp`). Commonly used to quantize animation timestamps, UV/texel coordinates, or slider/grid values to fixed step increments.
 * 
 * Parameters & Return Value:
 * - `fValue` (`[esp+0x4]`): input `float` value to round.
 * - `fStep` (`[esp+0x8]`, addressed at `[esp+0x10]` after `sub esp, 8`): non-zero `float` quantization step size.
 * - Returns `float` on x87 `ST(0)`: the nearest multiple of `fStep` (halfway values rounded toward +infinity via `+ 0.5f` followed by `floor`).
 * 
 * Algorithm & Side Effects:
 * 1. Loads `fValue` onto x87 `ST(0)`, divides by `fStep`, and adds `0.5f` (loaded from `.rdata` constant 0x006e1914).
 * 2. Stores the resulting `double` onto the 8-byte stack argument slot (`fstp QWORD PTR [esp]`) and invokes CRT `floor(double)` (`0x006b35a0`).
 * 3. Multiplies the floored double result in `ST(0)` by `fStep`, reclaims the 8-byte stack slot, and returns the result in `ST(0)`. Pure stateless math helper with no side effects.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy /Op-) with no frame pointer and default x87 precision (no redundant `fstp`/`fld` float truncation before return).
 */

extern "C" double FloorDouble(double dValue);

float RoundFloatToStep(float fValue, float fStep) {
    return (float)(FloorDouble(fValue / fStep + 0.5f) * fStep);
}
