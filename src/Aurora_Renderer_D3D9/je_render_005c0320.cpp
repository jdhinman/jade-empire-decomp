// Function: je_render_005c0320
// Address:  0x005c0320 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T18:53:39.164Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0320
/*
 * Notes:
 * Aurora Engine double-precision fast square-root (`FastSqrt`) in `Aurora_Renderer_D3D9.cpp` (98 bytes, `__cdecl`, taking `double dValue` and returning `double` in `st(0)`). Implements the IEEE-754 double-precision fast inverse square-root bit hack on the upper 32-bit word (`p[1] = (0xbfcd4600u - p[1]) >> 1`, equivalent to the magic constant `0x5fe6a300 - (hi >> 1)` for `1/sqrt(x)`), followed by four unrolled Newton-Raphson refinement steps `x = x * (1.5 - 0.5 * dValue * x * x)` and a final multiplication `dValue * x` to produce `sqrt(dValue)`.
 * 
 * Four Newton iterations converge to full IEEE-754 53-bit mantissa accuracy for positive finite inputs while avoiding the slow x87 `fsqrt` instruction on Pentium 4 targets (`/G7`). Edge cases: passing `0.0` yields `0.0` (after multiplying by `dValue`), while negative or NaN inputs produce undefined/NaN results. Critical ABI quirk for engine hooks: this function only modifies `eax` and `ecx` and preserves `edx`. Because `FastSqrt` is defined in the same TU as vector callers like `NormalizeVector` (`0x005c0ad0`) and `TestSweepAABB` (`0x005c55c0`), MSVC 7.1 relies on `edx` surviving calls to `0x005c0320`; any hook must preserve `edx`.
 */

double __cdecl FastSqrt(double dValue)
{
    double x = dValue;
    unsigned int* p = (unsigned int*)&x;
    double xhalf = 0.5 * dValue;
    p[1] = (0xbfcd4600u - p[1]) >> 1;
    x = x * (1.5 - xhalf * x * x);
    x = x * (1.5 - xhalf * x * x);
    x = x * (1.5 - xhalf * x * x);
    return dValue * (x * (1.5 - xhalf * x * x));
}
