// Function: je_crt_00669b30
// Address:  0x00669b30 (431 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:35:27.700Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00669b30
/*
 * Notes:
 * CAudioFocusController::BeginFocusMode (431 B, __thiscall) initiates Focus Mode timing, audio preset, and visual effect transitions on the audio/focus controller singleton.
 * 
 * Parameters: nFocusTimeScale (uint32_t, stored at +0x2e8), bPlayEffects (int32_t, stored at +0x2ec), and bApplyPreset (int32_t).
 * 
 * Algorithm & Offsets:
 * - Returns early if m_bInitialized (+0x260) is zero. Stores parameters, sets m_bFocusPending (+0x2d4) = 1, and returns if m_bFocusActive (+0x2cc) is already set.
 * - If m_bExitingFocus (+0x2d0) is active, queries CWorldTimer::GetWorldTime and SubtractWorldTimes against m_nFocusStartDay (+0x2d8) / m_nFocusStartTime (+0x2dc), updates the start time, and if elapsed < m_nFocusTransitionDuration (+0x2e0), sets duration = 500 - (duration - elapsed) to reverse the exit blend. Otherwise records current world time and sets duration to 500 ms.
 * - Sets m_bFocusActive = 1 and m_bExitingFocus = 0. If bPlayEffects is non-zero: when bApplyPreset is set and m_bPresetLocked (+0x30c) == 0, clears m_nPresetBlendTimer (+0x308) and sets m_nTargetAudioPreset (+0x2aa) = 0x0c1c if m_nCurrentAudioPreset (+0x2a8) differs; then fetches the player creature via g_pAppManager->m_pGameWorld->GetPlayerCreature() and plays "vfx_fnf_enterfocus" (mode 2) on its VFX controller (+0x1f8).
 * 
 * Codegen: 12-byte CExoString triggers SEH and a 0x14-byte local frame; MSVC 7.1 reuses dead parameter slots for address-taken timer locals, and an inline GetWorldTimer() accessor orders ECX loads before argument pushes.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocId;

    CExoString(const char* szText);
    ~CExoString();
};

class CWorldTimer {
public:
    void GetWorldTime(uint32_t* pCalendarDay, uint32_t* pTimeOfDay);
    void SubtractWorldTimes(uint32_t nDay1, uint32_t nTime1,
                            uint32_t nDay2, uint32_t nTime2,
                            uint32_t* pDiffDay, uint32_t* pDiffTime);
};

class CVisualEffectController {
public:
    void PlayVisualEffect(const CExoString& sEffectName, int32_t nMode);
};

class CGameCreature {
public:
    unsigned char m_pad000[0x1f8];
    CVisualEffectController m_vfxController;
};

class CGameWorld {
public:
    CGameCreature* GetPlayerCreature();
};

class CAppManager {
public:
    unsigned char m_pad000[0xa0];
    CGameWorld* m_pGameWorld;
    unsigned char m_pad0a4[0x2c];
    CWorldTimer* m_pWorldTimer;

    CWorldTimer* GetWorldTimer() { return m_pWorldTimer; }
};

extern CAppManager* g_pAppManager;

class CAudioFocusController {
public:
    unsigned char m_pad000[0x260];
    int32_t m_bInitialized;
    unsigned char m_pad264[0x44];
    uint16_t m_nCurrentAudioPreset;
    uint16_t m_nTargetAudioPreset;
    unsigned char m_pad2ac[0x20];
    int32_t m_bFocusActive;
    int32_t m_bExitingFocus;
    int32_t m_bFocusPending;
    uint32_t m_nFocusStartDay;
    uint32_t m_nFocusStartTime;
    uint32_t m_nFocusTransitionDuration;
    unsigned char m_pad2e4[0x4];
    uint32_t m_nFocusTimeScale;
    int32_t m_bPlayEffects;
    unsigned char m_pad2f0[0x18];
    int32_t m_nPresetBlendTimer;
    int32_t m_bPresetLocked;

    void BeginFocusMode(uint32_t nFocusTimeScale, int32_t bPlayEffects, int32_t bApplyPreset);
};

void CAudioFocusController::BeginFocusMode(uint32_t nFocusTimeScale, int32_t bPlayEffects, int32_t bApplyPreset) {
    int32_t bInit = m_bInitialized;
    if (!bInit) {
        return;
    }

    m_bPlayEffects = bPlayEffects;
    m_bFocusPending = 1;
    m_nFocusTimeScale = nFocusTimeScale;

    if (m_bFocusActive) {
        return;
    }

    if (m_bExitingFocus) {
        uint32_t nCurrentDay;
        uint32_t nCurrentTime;
        g_pAppManager->GetWorldTimer()->GetWorldTime(&nCurrentDay, &nCurrentTime);

        uint32_t nDiffDay;
        uint32_t nDiffTime;
        g_pAppManager->GetWorldTimer()->SubtractWorldTimes(
            nCurrentDay, nCurrentTime,
            m_nFocusStartDay, m_nFocusStartTime,
            &nDiffDay, &nDiffTime);

        m_nFocusStartDay = nCurrentDay;
        m_nFocusStartTime = nCurrentTime;
        if (nDiffTime < m_nFocusTransitionDuration) {
            m_nFocusTransitionDuration = 500 - (m_nFocusTransitionDuration - nDiffTime);
        }
    } else {
        g_pAppManager->GetWorldTimer()->GetWorldTime(&m_nFocusStartDay, &m_nFocusStartTime);
        m_nFocusTransitionDuration = 500;
    }

    m_bFocusActive = 1;
    m_bExitingFocus = 0;

    if (bPlayEffects) {
        if (bApplyPreset && !m_bPresetLocked) {
            m_nPresetBlendTimer = 0;
            if (m_nCurrentAudioPreset != 0x0c1c) {
                m_nTargetAudioPreset = 0x0c1c;
            }
        }

        CGameCreature* pPlayer = g_pAppManager->m_pGameWorld->GetPlayerCreature();
        if (pPlayer) {
            CExoString sVfx("vfx_fnf_enterfocus");
            pPlayer->m_vfxController.PlayVisualEffect(sVfx, 2);
        }
    }
}
