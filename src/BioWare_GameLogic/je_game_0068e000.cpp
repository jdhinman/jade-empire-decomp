// Function: je_game_0068e000
// Address:  0x0068e000 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:39:28.380Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e000
/*
 * Notes:
 * CMinigameActorBase::SpawnImpactActor (0x0068e000, 115 B) in BioWare_GameLogic.cpp initializes a flyer-minigame impact effect actor, attaches a "doneimpact" completion callback, and launches the "impact" animation on its animation controller.
 * 
 * Parameters & Key Struct Offsets (CMinigameActorBase):
 * - this (ECX -> ESI): minigame impact actor instance.
 * - nArg0, nArg1 (int, [esp+4], [esp+8]): initialization arguments forwarded to InitActor (0x00686340).
 * - nImpactContext (int, [esp+0xc]): stored in m_nImpactContext (+0xd4) upon successful initialization.
 * - +0x10 (CImpactAnimController* m_pAnimController): animation controller interface (vtable +0x18 PlayAnimation, +0x64 RegisterAnimCallback).
 * - +0xd4 (int m_nImpactContext): saved impact owner/context value.
 * - +0xd8 (int m_nImpactCallbackHandle): callback registration handle returned by RegisterAnimCallback.
 * 
 * Algorithm & Side Effects:
 * - Calls InitActor(nArg0, nArg1, 0, 1, 0, 0, 0) (0x00686340).
 * - If InitActor returns non-zero: saves nImpactContext into +0xd4, registers OnDoneImpactCallback (0x0068df20) for event "doneimpact" with context this, timeout 10.0f (0x41200000), and one-shot flag 1 via vtable +0x64, stores the returned handle in +0xd8, and calls PlayAnimation("impact", 1.0f, 1, 0, -1.0f, 0) via vtable +0x18.
 * - Returns the InitActor result (0 on failure, non-zero on success).
 * 
 * Compiler Codegen & Modding Notes:
 * - Passing float literals 10.0f, 1.0f, and -1.0f directly by value produces immediate 32-bit pushes (0x41200000, 0x3f800000, 0xbf800000) and matches all 41 instructions byte-for-byte on first attempt.
 * - Modders customizing minigame projectile impact visuals or timeout duration can adjust the "impact" animation name or the 10.0f callback timeout here.
 */

class CImpactAnimController {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0;
    virtual void Pad03() = 0; virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual void PlayAnimation(const char* szAnim, float fSpeed, int bLoop, int nFlags, float fBlend, int nLayer) = 0;
    virtual void Pad07() = 0; virtual void Pad08() = 0; virtual void Pad09() = 0;
    virtual void Pad0a() = 0; virtual void Pad0b() = 0; virtual void Pad0c() = 0;
    virtual void Pad0d() = 0; virtual void Pad0e() = 0; virtual void Pad0f() = 0;
    virtual void Pad10() = 0; virtual void Pad11() = 0; virtual void Pad12() = 0;
    virtual void Pad13() = 0; virtual void Pad14() = 0; virtual void Pad15() = 0;
    virtual void Pad16() = 0; virtual void Pad17() = 0; virtual void Pad18() = 0;
    virtual int RegisterAnimCallback(void (*pfnCallback)(), const char* szEvent, void* pContext, float fTimeout, int bOnce) = 0;
};

extern "C" void OnDoneImpactCallback();

class CMinigameActorBase {
public:
    unsigned char m_pad00[0x10];
    CImpactAnimController* m_pAnimController;
    unsigned char m_pad14[0xc0];
    int m_nImpactContext;
    int m_nImpactCallbackHandle;

    int InitActor(int nArg0, int nArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6);
    int SpawnImpactActor(int nArg0, int nArg1, int nImpactContext);
};

int CMinigameActorBase::SpawnImpactActor(int nArg0, int nArg1, int nImpactContext) {
    int bResult = InitActor(nArg0, nArg1, 0, 1, 0, 0, 0);
    if (bResult != 0) {
        m_nImpactContext = nImpactContext;
        m_nImpactCallbackHandle = m_pAnimController->RegisterAnimCallback(OnDoneImpactCallback, "doneimpact", this, 10.0f, 1);
        m_pAnimController->PlayAnimation("impact", 1.0f, 1, 0, -1.0f, 0);
    }
    return bResult;
}
