// Function: je_crt_00474440
// Address:  0x00474440 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:09:26.812Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00474440
/*
 * Notes:
 * SetBloomColor(float fRed, float fGreen, float fBlue) is a __cdecl rendering utility wrapper that updates the global post-process bloom/glow RGB color channels while preserving the currently configured bloom power/exponent.
 * 
 * It allocates a 16-byte stack frame containing an uninitialized local float fPower (at [esp+0x00]) followed by a 12-byte Vector3 vOldColor (at [esp+0x04..0x0c]) whose x, y, and z components are zero-initialized to 0.0f. It first invokes GetBloomParams(&vOldColor.x, &vOldColor.y, &vOldColor.z, &fPower), which reads the four global bloom floats (defaulting to RGB = 0.92f, 0.85f, 0.85f and power = 2.0f) into the supplied out-pointers. The returned RGB values in vOldColor are discarded, while the retrieved fPower is forwarded along with the caller's fRed, fGreen, and fBlue arguments to SetBloomParams(fRed, fGreen, fBlue, fPower), which writes the new RGB values, clamps the power parameter to at least 1.0f, and raises the renderer's dirty flag.
 * 
 * Under MSVC 7.1 /O2 /Oy, the compiler omits the frame pointer, allocates fPower before vOldColor on the 16-byte stack frame, schedules the three zero-stores into vOldColor right before the first __cdecl call, defers stack cleanup across both __cdecl calls, and merges both argument pops with the local frame tear-down into a single trailing add esp, 0x30.
 */

#include "je_common.h"

extern "C" void GetBloomParams(float* pRed, float* pGreen, float* pBlue, float* pPower);
extern "C" void SetBloomParams(float fRed, float fGreen, float fBlue, float fPower);

void SetBloomColor(float fRed, float fGreen, float fBlue)
{
    float fPower;
    Vector3 vOldColor;
    vOldColor.x = 0.0f;
    vOldColor.y = 0.0f;
    vOldColor.z = 0.0f;
    GetBloomParams(&vOldColor.x, &vOldColor.y, &vOldColor.z, &fPower);
    SetBloomParams(fRed, fGreen, fBlue, fPower);
}
