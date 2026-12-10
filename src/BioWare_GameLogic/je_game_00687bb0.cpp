// Function: je_game_00687bb0
// Address:  0x00687bb0 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:57:03.948Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687bb0
/*
 * Notes:
 * Subsystem: Flyer Minigame Impact Effect Controller (BioWare_GameLogic.cpp).
 * Role: Resets per-impact visual state, resolves an impact target from a source entity's origin vector, initializes the impact effect, and plays the `"impact"` animation when initialization succeeds.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CMinigameImpact*` in `ecx`):
 *   - `+0x10`: `CAnimController* m_pAnimController` (virtual `+0x18` = `PlayAnimation(const char*, float, int, int, float, int)`).
 *   - `+0xd4`: `int m_nState` (reset to `0`).
 *   - `+0xd8`: `float m_fScale` (reset to `1.0f` / `0x3f800000`).
 *   - `+0xdc`: `unsigned char m_bFinished` (reset to `0`).
 * - `pSource` (`CMinigameSource*`): source object whose 3D origin vector sits at `+0x14..+0x1c` and is passed by value to `ComputeImpactTarget(nParam, pSource->m_vOrigin)` (`0x653f10`).
 * - `nParam`, `nArg2`, `nArg3`: impact lookup parameter and secondary initialization arguments forwarded to `InitImpact` (`0x686340`).
 * 
 * Algorithm & Side Effects:
 * Clears state fields (`+0xd4 = 0`, `+0xd8 = 1.0f`, `+0xdc = 0`), evaluates `pSource->ComputeImpactTarget(nParam, pSource->m_vOrigin)` while pushing `nArg3` and `nArg2` right-to-left for `InitImpact`, and stores the return value in `edi`. If `InitImpact` returns non-zero, invokes virtual `m_pAnimController->PlayAnimation("impact", 1.0f, 0, 0, -1.0f, 0)` (speed `1.0f`, flags `0`, non-looping `0`, default blend `-1.0f`, layer `0`). Returns the `InitImpact` status code. Modders can swap the `"impact"` animation clip name or playback speed/blend parameters to customize minigame hit VFX.
 */

class CAnimController {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void PlayAnimation(const char* szName, float fSpeed, int nFlags, int bLoop, float fBlendTime, int nLayer);
};

class CMinigameSource {
public:
    unsigned char m_pad00[0x14];
    int m_nOriginX;                   // +0x14
    int m_nOriginY;                   // +0x18
    int m_nOriginZ;                   // +0x1c

    int ComputeImpactTarget(int nParam, int nX, int nY, int nZ);
};

class CMinigameImpact {
public:
    unsigned char m_pad00[0x10];
    CAnimController* m_pAnimController; // +0x10
    unsigned char m_pad14[0xc0];
    int m_nState;                     // +0xd4
    float m_fScale;                   // +0xd8
    unsigned char m_bFinished;        // +0xdc

    int InitImpact(int nTargetId, int nArg2, int nArg3);
    int TriggerImpact(CMinigameSource* pSource, int nParam, int nArg2, int nArg3);
};

int CMinigameImpact::TriggerImpact(CMinigameSource* pSource, int nParam, int nArg2, int nArg3) {
    m_nState = 0;
    m_fScale = 1.0f;
    m_bFinished = 0;
    int nResult = InitImpact(
        pSource->ComputeImpactTarget(nParam, pSource->m_nOriginX, pSource->m_nOriginY, pSource->m_nOriginZ),
        nArg2, nArg3);
    if (nResult != 0) {
        m_pAnimController->PlayAnimation("impact", 1.0f, 0, 0, -1.0f, 0);
    }
    return nResult;
}
