// Function: je_game_00666aa0
// Address:  0x00666aa0 (1400 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:20:54.949Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00666aa0
/*
 * Notes:
 * Role & Subsystem:
 * CInputManager::ProcessInputAction (0x00666aa0) is the core per-frame input evaluation and action-mapping function in the Jade Empire input subsystem. It reads current and previous raw device states for a given input code, maintains the 250 ms double-tap detection state machine on the output action structure, computes the mapped action value across 6 action modes (analog axis, digital edge, stick/button transition combine, analog trigger, press/release edge, and 2-bit prev/curr bitmask), and resets the global idle timer on any non-zero output.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CInputManager*, ecx/ebp): array of 4 CInputDevice entries (stride 0x33a8) starting at +0x00 (m_currState at +0x4d4, m_prevState at +0x4f0, m_bInvertMouseY at +0x6d8, m_nMouseSensitivity at +0x6dc, m_nLookSensitivity at +0x6e0), CKeyAxisChecker at +0x528, m_nActiveDevice at +0xd370, and m_nIdleFlag at +0xeaa4.
 * - pOut (CInputActionResult*, stack +4/esi): union { float m_fValue; int m_nValue; } at +0x00, m_nHoldTimeMs (+0x04), m_bDoubleTapArmed (+0x08), m_bInvertDoubleTap (+0x0c), m_uTapStartMs (+0x10), m_nTapCount (+0x14), m_nLastTapDir (+0x18).
 * - nDeviceIndex (stack +8), nInputCode (stack +12/edi), nActionType (stack +16).
 * 
 * Algorithm & Dispatch Modes:
 * 1. Reads current and previous raw input values via ReadInputValue (0x665c80).
 * 2. Double-tap tracker: on release (curr == 0, prev != 0) after a hold < 250 ms, arms double-tap via timeGetTime() and records axis inversion for codes 0x10/0x11 via CKeyAxisChecker::GetAxisState (0x5949d0). On press while armed in the same direction within 250 ms, increments m_nTapCount and updates m_nLastTapDir; otherwise resets or accumulates m_nHoldTimeMs by (int)(g_pAppManager->m_fTickTime * 1000.0f).
 * 3. Six-entry jump table on nActionType (0..5):
 *    - Case 0 (analog axis): applies quadratic mouse sensitivity scaling ((sens*0.5 + 2.5)^2 * 0.02475 * deltaX/Y) with optional Y inversion for codes 0x12/0x13, falls back to ApplyDeadzone(nCurrVal / 32768.0f) scaled by m_nLookSensitivity * 3 for look axes, or raw/+/-1.0f for digital axes 0..3.
 *    - Case 1 (digital edge): compares QuantizeAxis(curr) vs QuantizeAxis(prev) for sticks 0x10..0x13, or emits +/-1 on rising edge.
 *    - Case 3 (pressure/trigger): normalizes positive values by 1/255.0f.
 *    - Case 4 (press/release): passes through codes 0x1b/0x1c or emits +1 on press and -1 on release.
 *    - Case 5 (2-bit state): packs (prev << 1) | curr directly or with thresholds 0xa0 (codes 0xc/0xd) and 0x28.
 *    - Case 2 (transition combine): when output is still 0, combines previous and current quantized stick or button directions via CombineTransition (0x6660a0).
 *    - Default: clears pOut->m_nValue = 0 and breaks.
 * 4. If output is non-zero (both int and float != 0.0f), clears m_nIdleFlag, updates g_pAppManager timestamps at +0x50/+0x58 from g_pExoBase->m_pTimer->GetCurrentTime(), and clears g_bIdleModeFlag.
 * 
 * Compiler Codegen Notes:
 * Compiled under MSVC 7.1 /O2 /G7 (0x10 stack frame, zero SEH). Using default: pOut->m_nValue = 0; break; (rather than early return) triggers MSVC jump-threading to the epilogue and places the case 2 stick-quantization branch out-of-line after ret 0x10, matching all 411 instructions exactly.
 */

typedef int BOOL;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef unsigned __int64 uint64_t;

extern "C" __declspec(dllimport) uint32_t __stdcall timeGetTime();

struct CDeviceRawState {
    uint32_t m_aRaw[7];
};

struct CKeyAxisChecker {
    int GetAxisState(int nAxis);
};

struct CInputDevice {
    uint8_t m_pad000[0x4d4];
    CDeviceRawState m_currState;
    CDeviceRawState m_prevState;
    uint8_t m_pad50c[0x1cc];
    int m_bInvertMouseY;
    int m_nMouseSensitivity;
    int m_nLookSensitivity;
    uint8_t m_pad6e4[0x2cc4];
};

struct CInputActionResult {
    union {
        float m_fValue;
        int m_nValue;
    };
    int m_nHoldTimeMs;
    int m_bDoubleTapArmed;
    int m_bInvertDoubleTap;
    uint32_t m_uTapStartMs;
    int m_nTapCount;
    int m_nLastTapDir;
};

struct CMouseDelta {
    int m_nDeltaX;
    int m_nDeltaY;
};

extern CMouseDelta* g_pMouseDelta;

struct CExoTimer {
    uint64_t GetCurrentTime();
};

struct CExoBase {
    uint8_t m_pad00[0x04];
    CExoTimer* m_pTimer;
};

extern CExoBase* g_pExoBase;
extern uint8_t g_bIdleModeFlag;

struct CAppManager {
    uint8_t m_pad00[0x20];
    float m_fTickTime;
    uint8_t m_pad24[0x2c];
    uint64_t m_uLastInputTimeA;
    uint64_t m_uLastInputTimeB;
    void SetLastInputTimes(uint64_t uTime) { m_uLastInputTimeA = uTime; m_uLastInputTimeB = uTime; }
};

extern CAppManager* g_pAppManager;

class CInputManager {
public:
    void ProcessInputAction(CInputActionResult* pOut, int nDeviceIndex, int nInputCode, int nActionType);

    int ReadInputValue(CDeviceRawState* pState, int nInputCode);
    float ApplyDeadzone(int nDeviceIndex, int nInputCode, float fNormalized);
    int QuantizeAxis(int nRawVal);
    int EvalButtonDir(int nInputCode, int nRawVal, CDeviceRawState* pState);
    int CombineTransition(int nPrevState, int nCurrState);

    union {
        CInputDevice m_aDevices[4];
        struct {
            uint8_t m_pad000[0x528];
            CKeyAxisChecker m_keyChecker;
        };
    };
    uint8_t m_padCEA0[0x4d0];
    int m_nActiveDevice;
    uint8_t m_padD374[0x1730];
    int m_nIdleFlag;
};

void CInputManager::ProcessInputAction(CInputActionResult* pOut, int nDeviceIndex, int nInputCode, int nActionType) {
    CDeviceRawState* pCurr = &m_aDevices[nDeviceIndex].m_currState;
    int nCurrVal = ReadInputValue(pCurr, nInputCode);
    CDeviceRawState* pPrev = &m_aDevices[nDeviceIndex].m_prevState;
    int nPrevVal = ReadInputValue(pPrev, nInputCode);

    if (nCurrVal == 0) {
        if (nPrevVal != 0) {
            if (pOut->m_nHoldTimeMs < 0xfa) {
                pOut->m_uTapStartMs = timeGetTime();
                pOut->m_bDoubleTapArmed = 1;
                pOut->m_nLastTapDir = nPrevVal;
                if (nInputCode == 0x10) {
                    if (m_keyChecker.GetAxisState(2) > 0 && m_keyChecker.GetAxisState(3) > 0) {
                        pOut->m_bInvertDoubleTap = 1;
                    } else {
                        pOut->m_bInvertDoubleTap = 0;
                    }
                } else if (nInputCode == 0x11) {
                    if (m_keyChecker.GetAxisState(0) > 0 && m_keyChecker.GetAxisState(1) > 0) {
                        pOut->m_bInvertDoubleTap = 1;
                    } else {
                        pOut->m_bInvertDoubleTap = 0;
                    }
                } else {
                    pOut->m_bInvertDoubleTap = 0;
                }
            }
            pOut->m_nHoldTimeMs = 0;
        }
        if (pOut->m_nTapCount != 0) {
            if (timeGetTime() - pOut->m_uTapStartMs > 0xfa) {
                pOut->m_nTapCount = 0;
            }
        }
    } else {
        if (pOut->m_bDoubleTapArmed != 0) {
            if ((pOut->m_nLastTapDir > 0 && nCurrVal > 0) || (pOut->m_nLastTapDir < 0 && nCurrVal < 0)) {
                uint32_t uElapsed = timeGetTime() - pOut->m_uTapStartMs;
                pOut->m_uTapStartMs = 0;
                pOut->m_bDoubleTapArmed = 0;
                pOut->m_nHoldTimeMs = 0;
                if (uElapsed > 0xfa) {
                    pOut->m_nTapCount = 0;
                } else {
                    pOut->m_nTapCount += 1;
                    if (pOut->m_bInvertDoubleTap != 0) {
                        pOut->m_nLastTapDir = -nCurrVal;
                    } else {
                        pOut->m_nLastTapDir = nCurrVal;
                    }
                }
            } else {
                pOut->m_uTapStartMs = 0;
                pOut->m_bDoubleTapArmed = 0;
                pOut->m_nHoldTimeMs = 0;
                pOut->m_nTapCount = 0;
            }
        } else {
            pOut->m_nHoldTimeMs += (int)(g_pAppManager->m_fTickTime * 1000.0f);
        }
    }

    switch (nActionType) {
    case 0:
        if (nInputCode == 0x10 || nInputCode == 0x11 || nInputCode == 0x12 || nInputCode == 0x13) {
            float fSens = (float)m_aDevices[m_nActiveDevice].m_nMouseSensitivity;
            if (nInputCode == 0x12) {
                float fScale = fSens * 0.5f + 2.5f;
                pOut->m_fValue += (float)g_pMouseDelta->m_nDeltaX * (fScale * fScale * 0.02475f);
            } else if (nInputCode == 0x13) {
                float fScale = fSens * 0.5f + 2.5f;
                pOut->m_fValue += (float)g_pMouseDelta->m_nDeltaY * (fScale * fScale * 0.02475f);
                if (m_aDevices[m_nActiveDevice].m_bInvertMouseY != 0) {
                    pOut->m_fValue = -pOut->m_fValue;
                }
            }
            if (pOut->m_fValue == 0.0f) {
                if (nInputCode == 0x12 || nInputCode == 0x13) {
                    pOut->m_fValue = ApplyDeadzone(nDeviceIndex, nInputCode, (float)nCurrVal * (1.0f / 32768.0f)) * (float)(m_aDevices[m_nActiveDevice].m_nLookSensitivity * 3);
                } else {
                    pOut->m_fValue = ApplyDeadzone(nDeviceIndex, nInputCode, (float)nCurrVal * (1.0f / 32768.0f));
                }
            }
        } else {
            if (pOut->m_fValue == 0.0f) {
                if (nInputCode == 2 || nInputCode == 1) {
                    pOut->m_fValue = (float)nCurrVal * -1.0f;
                } else if (nInputCode == 3 || nInputCode == 0) {
                    pOut->m_fValue = (float)nCurrVal;
                }
            }
        }
        break;

    case 1:
        if (nInputCode == 0x10 || nInputCode == 0x11 || nInputCode == 0x12 || nInputCode == 0x13) {
            int nCurDir = QuantizeAxis(nCurrVal);
            int nPrevDir = QuantizeAxis(nPrevVal);
            if (nCurDir != nPrevDir) {
                pOut->m_nValue = nCurDir;
            }
        } else {
            if (nCurrVal != 0 && nPrevVal == 0) {
                if (nInputCode == 2 || nInputCode == 1) {
                    pOut->m_nValue = -1;
                } else {
                    pOut->m_nValue = 1;
                }
            }
        }
        break;

    case 3:
        if (nCurrVal > 0) {
            pOut->m_fValue = (float)nCurrVal * (1.0f / 255.0f);
        }
        break;

    case 4:
        if (nInputCode == 0x1b || nInputCode == 0x1c) {
            pOut->m_nValue = nCurrVal;
        } else if (nCurrVal != 0) {
            if (nPrevVal == 0) {
                pOut->m_nValue = 1;
            }
        } else if (nPrevVal != 0) {
            pOut->m_nValue = -1;
        }
        break;

    case 5:
        if (nInputCode == 2 || nInputCode == 3 || nInputCode == 0 || nInputCode == 1 ||
            nInputCode == 0x1d || nInputCode == 0x1e || nInputCode == 0x1f || nInputCode == 0x20 ||
            nInputCode == 0x21 || nInputCode == 0x22 || nInputCode == 0x23 || nInputCode == 0x24 ||
            nInputCode == 0x25 || nInputCode == 0x26 || nInputCode == 0x18 || nInputCode == 0x19 ||
            nInputCode == 0x1a || nInputCode == 0xa || nInputCode == 0xb) {
            pOut->m_nValue = (nPrevVal << 1) | nCurrVal;
        } else if (nInputCode == 0xc || nInputCode == 0xd) {
            pOut->m_nValue = ((nPrevVal > 0xa0) << 1) | (nCurrVal > 0xa0);
        } else {
            pOut->m_nValue = ((nPrevVal > 0x28) << 1) | (nCurrVal > 0x28);
        }
        break;

    case 2:
        if (nInputCode == 0x10 || nInputCode == 0x11 || nInputCode == 0x12 || nInputCode == 0x13) {
            if (pOut->m_nValue == 0) {
                pOut->m_nValue = CombineTransition(QuantizeAxis(nPrevVal), QuantizeAxis(nCurrVal));
            }
        } else {
            if (pOut->m_nValue == 0) {
                pOut->m_nValue = CombineTransition(EvalButtonDir(nInputCode, nPrevVal, pPrev), EvalButtonDir(nInputCode, nCurrVal, pCurr));
            }
        }
        break;

    default:
        pOut->m_nValue = 0;
        break;
    }

    if (pOut->m_nValue != 0 && pOut->m_fValue != 0.0f) {
        m_nIdleFlag = 0;
        CAppManager* pApp = g_pAppManager;
        pApp->m_uLastInputTimeB = pApp->m_uLastInputTimeA = g_pExoBase->m_pTimer->GetCurrentTime();
        g_bIdleModeFlag = 0;
    }
}
