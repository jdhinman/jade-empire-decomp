// Function: je_render_005ff720
// Address:  0x005ff720 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:44:32.950Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff720
/*
 * Notes:
 * Role / Subsystem:
 * `CD3D9Renderer::SetGamma` builds a 3-channel 16-bit display gamma lookup table (RGB, 256 entries per channel) for a given gamma exponent and applies it to the desktop display device via Win32 GDI `SetDeviceGammaRamp`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CD3D9Renderer`.
 * - `fGamma` (`[esp+0x4]`): 32-bit float gamma exponent.
 * - `bTemporary` (`[esp+0x8]`): boolean flag (`ret 0x8`); when `0`, persists `fGamma` into `this + 0xB0` (`m_fGamma`).
 * - Local stack frame (`0x608` bytes): `uint16_t aGammaRamp[3][256]` (1,536 = `0x600` bytes), a 4-byte `fild` spill slot for the inner index `i`, and a 4-byte MSVC 7.1 `/GS` security cookie (`0x00769DF4`) validated via `__security_check_cookie` (`0x006B2A40`).
 * 
 * Algorithm & Edge Cases:
 * If `!bTemporary`, records `m_fGamma = fGamma`. Loops across the 3 RGB channels (`nChannel = 0..2`) and all 256 ramp entries (`i = 0..255`), computing `nScaled = (int32_t)(pow(i / 255.0, (double)fGamma) * 255.0)` using CRT intrinsic `__CIpow` (`0x006B3710`) and `__ftol2` (`0x006B32A0`), then packs `(nScaled << 8) | i` into `aGammaRamp[nChannel][i]`. Calls `SetDeviceGammaRamp(GetDC(0), aGammaRamp)` (note: the returned screen DC is not released).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /G7 /GS` folds `i / 255.0` into multiplication by the double reciprocal `0.00392156862745098` (`0x007097E0`), multiplies by `255.0` (`0x00709938`), emits `xor ecx, ecx; mov ch, al; or ecx, esi` for the `(nScaled << 8) | i` 16-bit pack, and uses `add esi, 1` / `sub ebx, 1`, matching all 46 instructions cleanly.
 */

#include "je_common.h"
#include <windows.h>
#include <math.h>

struct CD3D9Renderer {
    uint8_t m_pad00[0xB0];
    float m_fGamma;

    void SetGamma(float fGamma, int32_t bTemporary);
};

void CD3D9Renderer::SetGamma(float fGamma, int32_t bTemporary) {
    if (!bTemporary) {
        m_fGamma = fGamma;
    }

    uint16_t aGammaRamp[3][256];
    for (int32_t nChannel = 0; nChannel < 3; ++nChannel) {
        for (int32_t i = 0; i < 256; ++i) {
            int32_t nScaled = (int32_t)(pow(i / 255.0, (double)fGamma) * 255.0);
            aGammaRamp[nChannel][i] = (uint16_t)((nScaled << 8) | i);
        }
    }

    SetDeviceGammaRamp(GetDC(0), aGammaRamp);
}
