// Function: je_crt_0058c260
// Address:  0x0058c260 (329 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:15:05.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058c260
/*
 * Notes:
 * OnStickScroll moves the GUI pointer vertically from a discrete direction command. Directions -3 and -1 apply a negative relative Y delta of twice the truncated accumulator; +1 and +3 apply the positive delta; -2 and +2 cancel the gesture, restore g_fBaseScrollRate, and clear m_bSyncHardwarePointer at +0x16e4. The first stack argument is unused and exists for the shared two-argument callback signature. After enough steps the handler increases s_fScrollRate by g_fScrollRateStep until g_fMaxScrollRate. Modders changing pointer speed should edit the 2.25f base and max, the 15.0f threshold, or the times-two pixel scale. Changing SetPointerPosition to treat the second argument as X would invert this handler vertical motion.
 */

extern float g_fBaseScrollRate;
extern float g_fScrollAccelThreshold;
extern float g_fMaxScrollRate;
extern float g_fScrollRateStep;

class CGuiMouseManager {
public:
    unsigned char m_pad00[0x16e4];
    unsigned char m_bSyncHardwarePointer;

    void SetPointerPosition(int nX, int nY, int bAbsolute);
    void OnStickScroll(int nUnused, int nDir);
};

void CGuiMouseManager::OnStickScroll(int nUnused, int nDir) {
    static float s_fScrollRate = g_fBaseScrollRate;
    static float s_fScrollAccum = 0.0f;
    static int s_nScrollSteps = 0;

    s_fScrollAccum += s_fScrollRate;
    if (s_fScrollAccum >= 1.0f) {
        switch (nDir) {
        case -3:
        case -1:
            m_bSyncHardwarePointer = 1;
            SetPointerPosition(0, -(int)s_fScrollAccum * 2, 0);
            s_nScrollSteps += 1;
            break;
        case 1:
        case 3:
            m_bSyncHardwarePointer = 1;
            SetPointerPosition(0, (int)s_fScrollAccum * 2, 0);
            s_nScrollSteps += 1;
            break;
        case -2:
        case 2:
            s_nScrollSteps = 0;
            s_fScrollRate = g_fBaseScrollRate;
            m_bSyncHardwarePointer = 0;
            break;
        }
        s_fScrollAccum = 0.0f;
    }

    if (s_nScrollSteps >= g_fScrollAccelThreshold) {
        s_nScrollSteps = 0;
        if (s_fScrollRate < g_fMaxScrollRate) {
            s_fScrollRate += g_fScrollRateStep;
        }
    }
}
