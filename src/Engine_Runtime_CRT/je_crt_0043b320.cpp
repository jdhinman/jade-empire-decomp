// Function: je_crt_0043b320
// Address:  0x0043b320 (167 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:26:01.093Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043b320
/*
 * Notes:
 * CCombatController::CheckStaggerThreshold (0x0043b320, 167 bytes, __thiscall, 2 stack args, ret 0x8) evaluates a damage or impulse magnitude against the owning creature's globally scaled combat threshold and enqueues a light or heavy combat event when met.
 * 
 * Parameters & object layout:
 * - fAmount (float, [esp+4]): incoming damage or impact magnitude.
 * - bHeavyHit (int, [esp+8]): non-zero selects event type 2; zero selects event type 3.
 * - CCombatController: m_pOwner (CCreature*) at +0x04, m_pEvents (CCombatEventQueue*) at +0x80.
 * - CCreature: m_pCombatStats (CCombatStats*) at +0x524.
 * - CCombatStats: m_fThreshold (float) at +0x44.
 * - g_pGameApp: m_fGlobalScale (float) at +0x20.
 * 
 * Algorithm & side effects:
 * 1. Reads m_pOwner->m_pCombatStats; returns immediately if NULL.
 * 2. Computes m_pOwner->m_pCombatStats->m_fThreshold * g_pGameApp->m_fGlobalScale in x87 precision and returns early if strictly greater than fAmount.
 * 3. Initializes a zero Vector3 {0.0f, 0.0f, 0.0f} on the 12-byte local stack frame and passes it by value to m_pEvents->PushEvent(bHeavyHit ? 2 : 3, 0, fAmount, vZero).
 * 
 * Compiler codegen:
 * - Keeping m_pOwner->m_pCombatStats uncached in a local gives the left operand higher expression tree depth than g_pGameApp->m_fGlobalScale, causing MSVC 7.1 to load m_fThreshold via fld before fetching g_pGameApp into EDX for fmul.
 * - Testing `scaledThreshold > fAmount` with an early return emits `fcomp; fnstsw ax; test ah, 0x41; je exit`.
 * - MSVC hoists `sub esp, 0xc` and the reverse-order zero initialization of `vZero` above the `bHeavyHit` branch and tail-duplicates the epilogue.
 */

#include "je_common.h"

struct CCombatStats {
    uint8_t m_pad00[0x44];
    float m_fThreshold; // +0x44
};

struct CCreature {
    uint8_t m_pad00[0x524];
    CCombatStats* m_pCombatStats; // +0x524
};

struct CGameApp {
    uint8_t m_pad00[0x20];
    float m_fGlobalScale; // +0x20
};

extern CGameApp* g_pGameApp;

struct CCombatEventQueue {
    void PushEvent(int nEventType, int nFlags, float fValue, Vector3 vOffset);
};

struct CCombatController {
    uint8_t m_pad00[0x04];
    CCreature* m_pOwner;           // +0x04
    uint8_t m_pad08[0x78];
    CCombatEventQueue* m_pEvents;  // +0x80

    void CheckStaggerThreshold(float fAmount, int bHeavyHit);
};

void CCombatController::CheckStaggerThreshold(float fAmount, int bHeavyHit) {
    if (m_pOwner->m_pCombatStats != 0) {
        if (m_pOwner->m_pCombatStats->m_fThreshold * g_pGameApp->m_fGlobalScale > fAmount) {
            return;
        }
        Vector3 vZero;
        vZero.z = 0.0f;
        vZero.y = 0.0f;
        vZero.x = 0.0f;
        if (bHeavyHit != 0) {
            m_pEvents->PushEvent(2, 0, fAmount, vZero);
        } else {
            m_pEvents->PushEvent(3, 0, fAmount, vZero);
        }
    }
}
