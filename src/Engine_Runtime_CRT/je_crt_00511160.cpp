// Function: je_crt_00511160
// Address:  0x00511160 (405 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:58:45.231Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00511160
/*
 * Notes:
 * CRumbleManager::UpdateRumble (0x00511160, 405 B) in Engine_Runtime_CRT.cpp advances all active gamepad force-feedback/rumble effect instances, culls filtered or completed entries in reverse order, computes the peak intensity across both motor channels, and submits the maximum value to the rumble hardware device.
 * 
 * Parameters & Key Struct Offsets (CRumbleManager):
 * - this (ECX -> EBP): CRumbleManager* (+0x00 CRumblePresetList m_aPresets with 48-byte presets and Evaluate 0x00510ed0; +0x0c CRumbleInstanceList m_aActive with 16-byte instances and RemoveAt 0x00510fb0; +0x18 int m_bEnabled; +0x1c int m_bFilterMode; +0x20 int m_nFilterThreshold).
 * - fDeltaTime (float, [esp+4]): primary simulation time step; fAltDeltaTime (float, [esp+8]): alternate time step used when instance +0x0c m_bUseAltDelta != 0.
 * - CRumbleInstance (16 B): +0x00 m_nPresetIndex, +0x04 float m_fElapsed, +0x08 m_bFirstFrame, +0x0c m_bUseAltDelta.
 * - g_pAppManager (0x0076c924) + 0xdc: CRumbleDevice::SetRumble(1, fOutput, 600000, -1) (0x00666760).
 * 
 * Algorithm & Side Effects:
 * - Returns immediately if m_bEnabled == 0. Initializes fMaxLow = 0.0f and fMaxHigh = 0.0f.
 * - If fDeltaTime > 0.0f, scans m_aActive in reverse (i = m_nNum - 1 down to 0) using bounds-checked operator[] (exobase.h:0x72b).
 * - Removes entries failing the mode/threshold filter ((m_bFilterMode != 0 && idx < threshold) || (m_bFilterMode == 0 && idx >= threshold)).
 * - Clears m_bFirstFrame on the first tick, or increments m_fElapsed by fAltDeltaTime / fDeltaTime.
 * - Evaluates m_aPresets[idx].Evaluate(m_fElapsed, &fCurLow, &fCurHigh); removes the instance if it returns 0, otherwise updates fMaxLow = max(fMaxLow, fCurLow) and fMaxHigh = max(fMaxHigh, fCurHigh).
 * - Dispatches max(fMaxLow, fMaxHigh) to SetRumble(1, fOutput, 600000, -1).
 * 
 * Compiler Codegen & Modding Notes:
 * - Writing if/else without continue merges both RemoveAt(i) call sites at L42, and ternary (fMax > fCur) ? fMax : fCur emits exact fld fMax; fcomp fCur; test ah, 0x41; je across all 121 instructions.
 * - Modders disabling or scaling gamepad rumble intensity can toggle m_bEnabled (+0x18) or hook SetRumble at 0x00666760.
 */

class CDebugAssertLogger {
public:
    void ReportAssertion(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x8];
    CDebugAssertLogger* m_pLogger;
};

extern CExoBaseGlobals* g_pExoBaseGlobals;

class CRumbleDevice {
public:
    void SetRumble(int nChannel, float fStrength, int nDurationMs, int nParam);
};

struct CAppManager {
    unsigned char m_pad00[0xdc];
    CRumbleDevice m_rumbleDevice;
};

extern CAppManager* g_pAppManager;

struct CRumblePreset {
    unsigned char m_data[0x30];

    int Evaluate(float fElapsed, float* pOutLow, float* pOutHigh);
};

class CRumblePresetList {
public:
    int m_nNum;
    int m_nArraySize;
    CRumblePreset* m_pElements;

    CRumblePreset& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBaseGlobals->m_pLogger->ReportAssertion(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CRumbleInstance {
    int m_nPresetIndex;
    float m_fElapsed;
    int m_bFirstFrame;
    int m_bUseAltDelta;
};

class CRumbleInstanceList {
public:
    int m_nNum;
    int m_nArraySize;
    CRumbleInstance* m_pElements;

    void RemoveAt(int nIndex);

    CRumbleInstance& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBaseGlobals->m_pLogger->ReportAssertion(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CRumbleManager {
public:
    CRumblePresetList m_aPresets;
    CRumbleInstanceList m_aActive;
    int m_bEnabled;
    int m_bFilterMode;
    int m_nFilterThreshold;

    void UpdateRumble(float fDeltaTime, float fAltDeltaTime);
};

void CRumbleManager::UpdateRumble(float fDeltaTime, float fAltDeltaTime) {
    if (m_bEnabled == 0) {
        return;
    }

    float fMaxLow = 0.0f;
    float fMaxHigh = 0.0f;

    if (fDeltaTime > 0.0f) {
        for (int i = m_aActive.m_nNum - 1; i >= 0; --i) {
            CRumbleInstance& rInst = m_aActive[i];
            int nPresetIdx = rInst.m_nPresetIndex;
            if ((m_bFilterMode != 0 && nPresetIdx < m_nFilterThreshold) ||
                (m_bFilterMode == 0 && nPresetIdx >= m_nFilterThreshold)) {
                m_aActive.RemoveAt(i);
            } else {
                if (rInst.m_bFirstFrame != 0) {
                    rInst.m_bFirstFrame = 0;
                } else {
                    rInst.m_fElapsed += (rInst.m_bUseAltDelta != 0) ? fAltDeltaTime : fDeltaTime;
                }

                float fCurLow;
                float fCurHigh;
                if (m_aPresets[nPresetIdx].Evaluate(rInst.m_fElapsed, &fCurLow, &fCurHigh)) {
                    fMaxLow = (fMaxLow > fCurLow) ? fMaxLow : fCurLow;
                    fMaxHigh = (fMaxHigh > fCurHigh) ? fMaxHigh : fCurHigh;
                } else {
                    m_aActive.RemoveAt(i);
                }
            }
        }
    }

    float fOutput = (fMaxLow > fMaxHigh) ? fMaxLow : fMaxHigh;
    g_pAppManager->m_rumbleDevice.SetRumble(1, fOutput, 600000, -1);
}
