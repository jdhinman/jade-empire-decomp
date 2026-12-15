// Function: je_game_0068a740
// Address:  0x0068a740 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:58:15.342Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068a740
/*
 * Notes:
 * VectorToHeadingDegrees (VA 0x0068a740, 76 bytes, BioWare_GameLogic.cpp) converts a normalized 2D direction vector (x, y) into a counter-clockwise heading angle in degrees within [0, 360). Called from je_game_0068b050.
 * 
 * Parameters (__stdcall / callee-clean 1-arg, ret 0x4):
 * - vDir (stack +0x4, passed as const Vector2& / const Vector3&): pointer to a vector whose X component is at +0x00 and Y component is at +0x04.
 * 
 * Algorithm & Side Effects:
 * 1. Computes fAngle = asin(vDir.y) in radians using the CRT x87 intrinsic __CIasin (VA 0x006B3960), yielding an angle in [-pi/2, +pi/2].
 * 2. Checks if vDir.x < 0.0f (Quadrants II and III): if so, reflects across the Y axis via (pi - fAngle) (pi = 3.1415927f at 0x006E4810), scales to degrees by 57.29578f (180/pi at 0x006E3794), and returns immediately.
 * 3. Otherwise (vDir.x >= 0.0f, Quadrants I and IV): if vDir.y < 0.0f, wraps the negative Quadrant IV angle into [3*pi/2, 2*pi) by adding 2*pi (6.2831855f at 0x006E3694).
 * 4. Multiplies the adjusted radian angle by 57.29578f and returns the result on x87 ST(0).
 * 
 * Edge Cases & Compiler Codegen Notes:
 * Assumes vDir is unit-length (|vDir.y| <= 1.0f) so asin does not produce NaN. Under MSVC 7.1 (/O2 /Oi /Oy), asin lowers directly to fld DWORD PTR [esi+0x4]; call __CIasin, keeping fAngle on ST(0) across both fcomp 0.0f / fnstsw ax / test ah, 0x5 / jp comparisons and emitting an inline early-return epilogue for the vDir.x < 0.0f branch, matching all 22 instructions with zero stack delta.
 */

#include "je_common.h"
#include <math.h>

float __stdcall VectorToHeadingDegrees(const Vector2& vDir) {
    float fAngle = (float)asin((double)vDir.y);
    if (vDir.x < 0.0f) {
        return (3.1415927f - fAngle) * 57.29578f;
    }
    if (vDir.y < 0.0f) {
        fAngle += 6.2831855f;
    }
    return fAngle * 57.29578f;
}
