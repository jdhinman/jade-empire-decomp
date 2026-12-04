// Function: je_render_005c0a00
// Address:  0x005c0a00 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T19:16:10.816Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0a00
/*
 * Notes:
 * Aurora Engine in-place 3D vector normalization method (`CVector::Normalize`) in `Aurora_Renderer_D3D9.cpp` (103 bytes, `__thiscall` with `this` in `ecx`). Computes the squared Euclidean length `z*z + y*y + x*x` and invokes the TU-local `FastSqrt` (`0x005c0320`). If the resulting magnitude falls below the near-zero epsilon threshold (`dLen < 1e-6`), overwrites `*this` with the unit X-axis fallback `(1.0f, 0.0f, 0.0f)` using integer stores (`0x3f800000`, `0`, `0`) to avoid divide-by-zero NaNs on degenerate vectors. Otherwise computes `float fInv = 1.0f / (float)dLen` (`fdivr dword`) and scales `x`, `y`, and `z` in-place.
 * 
 * Companion to out-of-place `NormalizeVector` (`0x005c0ad0`), called extensively by UI and math routines (`0x00437770`, `0x00437b10`, `0x00438210`, `0x00439110`, `0x0043d220`, `0x00451800`). ABI/hooking warning: MSVC 7.1 moves `this` from `ecx` into `edx` and relies on intra-TU register-preservation analysis of `0x005c0320` to keep `edx` intact across the call; hooking `0x005c0320` without preserving `edx` will corrupt `this`.
 */

static double __cdecl FastSqrt(double dValue);
struct CVector {
    float x, y, z;
    void Normalize();
};
void CVector::Normalize()
{
    float fx = x;
    float fy = y;
    float fz = z;
    double dLen = FastSqrt((double)(fz * fz + fy * fy + fx * fx));
    if (dLen < 0.000001) {
        x = 1.0f;
        y = 0.0f;
        z = 0.0f;
        return;
    }
    float fInv = 1.0f / (float)dLen;
    x *= fInv;
    y *= fInv;
    z *= fInv;
}

static double __cdecl FastSqrt(double dValue)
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
