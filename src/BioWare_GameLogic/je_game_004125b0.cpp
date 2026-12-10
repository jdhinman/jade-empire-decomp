// Function: je_game_004125b0
// Address:  0x004125b0 (358 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:17:10.094Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004125b0
/*
 * Notes:
 * CCameraAngleHelper::ComputeAngleBetween (BioWare_GameLogic.cpp, 0x004125b0, 358 bytes) computes the angle in degrees between two 3D direction vectors using one of three precision/hysteresis modes.
 * 
 * Parameters (thiscall, ret 0x20):
 * - vA, vB (SVector3, passed by value): Normalized 3D direction vectors whose dot product drives the calculation.
 * - nMode (int): Mode selector (0 = exact floored angle with optional 90-degree clamp, 1 = floored angle with +/-10-degree hysteresis around |m_fLastAngle|, 2 = discrete cosine threshold table).
 * - bClamp90 (int): When non-zero in mode 0, clamps angles exceeding 90.0f to 90.0f.
 * 
 * Key struct fields:
 * - CCameraAngleHelper::m_fLastAngle (+0xA4): Previously recorded angle used as default return value and mode-1 hysteresis anchor.
 * 
 * Algorithm and side effects:
 * 1. Computes fDot = vB.z * vA.z + vB.y * vA.y + vB.x * vA.x and loads m_fLastAngle.
 * 2. Mode 0: Evaluates floor(|acos(fDot) * 57.295776f|), optionally clamping > 90.0f to 90.0f.
 * 3. Mode 1: Evaluates the same floored angle; if within [|m_fLastAngle| - 10, |m_fLastAngle| + 10], returns |m_fLastAngle| to suppress jitter, else returns the newly computed angle.
 * 4. Mode 2: Quantizes fDot against cosine thresholds 0.9962 -> 1, 0.9659 -> 5, 0.7071 -> 25, 0.4226 -> 45, 0.0 -> 65, else 90 degrees.
 * 
 * Compiler codegen notes:
 * Using standard math.h acos/fabs/floor emits the exact _CIacos intrinsic call (0x6b34d0), inline fabs, and floor call (0x6b35a0) with zero stack frame and a single callee-saved esi.
 */

#include <math.h>

struct SVector3 {
    float x;
    float y;
    float z;
};

class CCameraAngleHelper {
public:
    uint32_t m_pad00[0xA4 / 4];
    float m_fLastAngle; // +0xA4

    float ComputeAngleBetween(SVector3 vA, SVector3 vB, int nMode, int bClamp90);
};

float CCameraAngleHelper::ComputeAngleBetween(SVector3 vA, SVector3 vB, int nMode, int bClamp90)
{
    float fDot = vA.x * vB.x + vA.y * vB.y + vA.z * vB.z;
    float fResult = m_fLastAngle;

    if (nMode == 0) {
        fResult = (float)floor(fabs((double)((float)acos((double)fDot) * 57.2957763671875f)));
        if (bClamp90 != 0 && !(fResult < 90.0f)) {
            fResult = 90.0f;
        }
    } else if (nMode == 1) {
        fResult = floorf(fabsf(acosf(fDot) * 57.2957763671875f));
        float fAbs = (float)fabs((double)m_fLastAngle);
        if (fResult >= fAbs - 10.0f && fResult <= fAbs + 10.0f) {
            return fAbs;
        }
    } else if (nMode == 2) {
        if (fDot > 0.9962f) {
            return 1.0f;
        } else if (fDot > 0.9659f) {
            return 5.0f;
        } else if (fDot > 0.7071f) {
            return 25.0f;
        } else if (fDot > 0.4226f) {
            return 45.0f;
        } else if (fDot > 0.0f) {
            return 65.0f;
        } else {
            fResult = 90.0f;
        }
    }

    return fResult;
}
