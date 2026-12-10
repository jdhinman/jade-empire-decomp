// Function: je_game_006661d0
// Address:  0x006661d0 (188 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:17:20.602Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006661d0
/*
 * Notes:
 * CInputDeviceManager::ApplyAxisDeadzone (input / gamepad analog-stick processing subsystem) applies per-controller, per-axis deadzone filtering and linear rescaling to a normalized analog axis reading in [-1, 1].
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CInputDeviceManager instance containing per-controller deadzone records starting at +0x3810 with stride 0x33A8 bytes per controller:
 *   - +0x3810: m_fLeftX (axis 16 / 0x10)
 *   - +0x3814: m_fLeftY (axis 17 / 0x11)
 *   - +0x3818: m_fRightX (axis 18 / 0x12)
 *   - +0x381C: m_fRightY (axis 19 / 0x13)
 * - nController ([esp+0x4]): zero-based controller index.
 * - nAxis ([esp+0x8]): input axis enum (16..19 select the four analog stick axes).
 * - fRawValue ([esp+0xC]): signed raw axis reading (callee cleans 12 bytes via ret 0xC).
 * 
 * Algorithm & Side Effects:
 * 1. Computes fAbs = fabs(fRawValue).
 * 2. Dispatches on nAxis via a 4-entry jump table (cases 16..19) to load the configured deadzone threshold for that controller and axis, defaulting to 1.0f for any unsupported axis ID.
 * 3. If fAbs > fDeadzone, linearly rescales the active range to [0, 1] via (fAbs - fDeadzone) / (1.0f - fDeadzone), restoring the original sign via negation (fchs) when fRawValue < 0.0f.
 * 4. Returns 0.0f whenever fAbs <= fDeadzone (including unknown axes with default 1.0f). Pure read-only calculation.
 * 
 * Compiler Codegen Notes:
 * Using fabs from <math.h> emits inline x87 fabs, the dense 4-case switch on 16..19 generates add eax, -16; cmp eax, 3; ja default; jmp [eax*4+table], and placing the rescaling inside if (fAbs > fDeadzone) emits the exact test ah, 0x41; jne branch to the trailing return 0.0f epilogue.
 */

#include "je_common.h"
#include <math.h>

struct SControllerState {
    uint8_t m_pad00[0x33A8];
};

struct SControllerConfig {
    uint8_t m_pad00[0x33A8];
};

class CInputDeviceManager {
public:
    uint8_t m_pad00[0x3810];
    struct SAxisDeadzones {
        float m_fLeftX;
        float m_fLeftY;
        float m_fRightX;
        float m_fRightY;
        uint8_t m_pad10[0x3398];
    } m_aDeadzones[4];

    float ApplyAxisDeadzone(int32_t nController, int32_t nAxis, float fRawValue);
};

float CInputDeviceManager::ApplyAxisDeadzone(int32_t nController, int32_t nAxis, float fRawValue) {
    float fAbs = (float)fabs(fRawValue);
    float fDeadzone;

    switch (nAxis) {
    case 16:
        fDeadzone = m_aDeadzones[nController].m_fLeftX;
        break;
    case 17:
        fDeadzone = m_aDeadzones[nController].m_fLeftY;
        break;
    case 18:
        fDeadzone = m_aDeadzones[nController].m_fRightX;
        break;
    case 19:
        fDeadzone = m_aDeadzones[nController].m_fRightY;
        break;
    default:
        fDeadzone = 1.0f;
        break;
    }

    if (fAbs > fDeadzone) {
        float fScaled = (fAbs - fDeadzone) / (1.0f - fDeadzone);
        if (fRawValue < 0.0f) {
            return -fScaled;
        }
        return fScaled;
    }
    return 0.0f;
}
