// Function: je_crt_00467750
// Address:  0x00467750 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:53:49.614Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00467750
/*
 * Notes:
 * CInterpolator::LerpFloat performs linear interpolation between two single-precision floating-point values passed by const reference using a scalar interpolation factor fAlpha. Using the __thiscall convention with three stack parameters—const float& fStart ([esp+0x4]), const float& fEnd ([esp+0x8]), and float fAlpha ([esp+0xC]) cleaned via ret 0xC—it returns the interpolated float in x87 st(0).
 * 
 * The function computes (fEnd - fStart) * fAlpha + fStart without clamping fAlpha to [0.0f, 1.0f] and without referencing the this pointer. Both reference pointers must be valid and non-null.
 * 
 * Under MSVC 7.1 /O2, evaluating (fEnd - fStart) * fAlpha + fStart loads fEnd first, subtracts fStart, multiplies by fAlpha, and adds fStart, reusing eax for both pointer loads to produce the exact 7-instruction sequence across all 21 bytes.
 */

class CInterpolator {
public:
    float LerpFloat(const float& fStart, const float& fEnd, float fAlpha);
};

float CInterpolator::LerpFloat(const float& fStart, const float& fEnd, float fAlpha) {
    return (fEnd - fStart) * fAlpha + fStart;
}
