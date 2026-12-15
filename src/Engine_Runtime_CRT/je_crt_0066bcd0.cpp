// Function: je_crt_0066bcd0
// Address:  0x0066bcd0 (403 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:15:59.958Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066bcd0
/*
 * Notes:
 * Implements CClientCreature::ExitFocusMode, which transitions a creature out of combat Focus Mode, updates the transition timer, resets focus animation state if requested, and plays the exit-focus visual effect on the player object.
 * 
 * Parameters & Layout:
 * - __thiscall on CClientCreature taking (int bPlayEffects, int bCheckAnimation) with callee stack cleanup (ret 0x8).
 * - Key creature fields: m_pFocusController (+0x260), m_nAnimStateA/B (uint16_t at +0x2A8/+0x2AA), m_bFocusEntering (+0x2CC), m_bFocusExiting (+0x2D0), m_bFocusActive (+0x2D4), m_nFocusStartDay (+0x2D8), m_nFocusStartTime (+0x2DC), and m_nFocusTransitionDuration (+0x2E0).
 * - Uses g_pExoBase->GetClientApp() (+0xA0) and g_pExoBase->GetWorldTimer() (+0xD0), plus CClientObject::m_vfxController at +0x1F8.
 * 
 * Algorithm & Side Effects:
 * - Returns early if focus controller is null or m_bFocusActive is 0; clears m_bFocusActive and returns early if m_bFocusExiting is already set.
 * - If still entering focus (m_bFocusEntering != 0), computes elapsed world time since m_nFocusStartDay/Time; if elapsed time is less than m_nFocusTransitionDuration (unsigned comparison), rescales duration to nElapsedTime - m_nFocusTransitionDuration + 500 ms so the exit blends smoothly from partial entry. Otherwise captures current world time and sets duration to 500 ms.
 * - Clears m_bFocusEntering, sets m_bFocusExiting = 1. When bPlayEffects != 0, resets focus animation if bCheckAnimation != 0 and both animation state fields equal 0xC1C, then triggers "vfx_fnf_exitfocus" (mode 2) on the player object's VFX controller.
 * 
 * Compiler Notes:
 * - Inline getters (GetFocusController, GetWorldTimer, GetClientApp) reproduce the exact test eax,eax check, hoisted WorldTimer load, and ECX pre-load before SubtractWorldTimes; named local CExoStringEx sVfx produces the EH frame and lea edx,[esp+0x18] argument pass.
 */

#include "je_common.h"

class CExoStringEx : public CExoString {
public:
    int m_nMemoryPool;

    CExoStringEx(const char* sText);
    ~CExoStringEx();
};

class CWorldTimer {
public:
    void GetWorldTime(uint32_t* pnCalendarDay, uint32_t* pnTimeOfDay);
    void SubtractWorldTimes(
        uint32_t nDay1, uint32_t nTime1,
        uint32_t nDay2, uint32_t nTime2,
        uint32_t* pnResultDay, uint32_t* pnResultTime);
};

class CVisualEffectController {
public:
    void PlayVisualEffect(const CExoStringEx& sEffectName, int nMode);
};

class CClientObject {
public:
    unsigned char m_pad00[0x1F8];
    CVisualEffectController m_vfxController;
};

class CClientExoApp {
public:
    CClientObject* GetPlayerObject();
};

struct CExoBase {
    unsigned char m_pad00[0xA0];
    CClientExoApp* m_pClientApp;
    unsigned char m_padA4[0x2C];
    CWorldTimer* m_pWorldTimer;

    CClientExoApp* GetClientApp() { return m_pClientApp; }
    CWorldTimer* GetWorldTimer() { return m_pWorldTimer; }
};

extern CExoBase* g_pExoBase;

class CClientCreature {
public:
    unsigned char m_pad00[0x260];
    void* m_pFocusController;
    unsigned char m_pad264[0x44];
    uint16_t m_nAnimStateA;
    uint16_t m_nAnimStateB;
    unsigned char m_pad2AC[0x20];
    int m_bFocusEntering;
    int m_bFocusExiting;
    int m_bFocusActive;
    uint32_t m_nFocusStartDay;
    uint32_t m_nFocusStartTime;
    uint32_t m_nFocusTransitionDuration;

    void* GetFocusController() { return m_pFocusController; }
    void ResetFocusAnimation();
    void ExitFocusMode(int bPlayEffects, int bCheckAnimation);
};

void CClientCreature::ExitFocusMode(int bPlayEffects, int bCheckAnimation) {
    if (!GetFocusController() || !m_bFocusActive) {
        return;
    }

    m_bFocusActive = 0;
    if (m_bFocusExiting) {
        return;
    }

    if (m_bFocusEntering) {
        uint32_t nCurrentDay;
        uint32_t nCurrentTime;
        g_pExoBase->GetWorldTimer()->GetWorldTime(&nCurrentDay, &nCurrentTime);

        uint32_t nElapsedDays;
        uint32_t nElapsedTime;
        g_pExoBase->GetWorldTimer()->SubtractWorldTimes(
            nCurrentDay, nCurrentTime,
            m_nFocusStartDay, m_nFocusStartTime,
            &nElapsedDays, &nElapsedTime);

        m_nFocusStartDay = nCurrentDay;
        m_nFocusStartTime = nCurrentTime;
        if (nElapsedTime < m_nFocusTransitionDuration) {
            m_nFocusTransitionDuration = nElapsedTime - m_nFocusTransitionDuration + 500;
        }
    } else {
        g_pExoBase->GetWorldTimer()->GetWorldTime(&m_nFocusStartDay, &m_nFocusStartTime);
        m_nFocusTransitionDuration = 500;
    }

    m_bFocusEntering = 0;
    m_bFocusExiting = 1;

    if (bPlayEffects) {
        if (bCheckAnimation && m_nAnimStateA == 0xC1C && m_nAnimStateB == 0xC1C) {
            ResetFocusAnimation();
        }
        CClientObject* pPlayer = g_pExoBase->GetClientApp()->GetPlayerObject();
        if (pPlayer) {
            CExoStringEx sVfx("vfx_fnf_exitfocus");
            pPlayer->m_vfxController.PlayVisualEffect(sVfx, 2);
        }
    }
}
