// Function: je_crt_004b9040
// Address:  0x004b9040 (1046 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:31:47.221Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b9040
/*
 * Notes:
 * Role & Subsystem:
 * CCreature::UpdateCameraFade (0x004b9040) manages per-frame camera-occlusion alpha fading for creatures in the Jade Empire creature/rendering subsystem. Whenever a creature stands along or close to the line segment connecting the active camera to the player creature, this routine smoothly fades the creature's primary (0xff) and optional secondary (0xfe) model parts down toward 0.4f alpha and queues an avoidance/stepping animation if the creature is directly within fade radius of the player.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CCreature*, ecx/esi): m_vPos (CVector) at +0x44, m_pAppearance (CCreatureAppearance*) at +0x524 (GetHeight at 0x4503a0), m_bFadeOverride (int) at +0x748, m_fBaseAlpha (float) at +0x790; virtual slots +0x7c (GetAI), +0xcc (GetVisual), +0xdc (GetFadeRadius).
 * - CVisualObject: virtual +0x0c (GetModelPart(int)) returning CModelPart* (virtual +0x114 SetAlpha(float), +0x118 GetAlpha()).
 * - Globals: g_pAppManager->m_pModuleMgr (+0xa0): m_pCamera at +0x124 (virtual +0x28 GetPosition), m_uCutsceneMode (uint32_t) at +0x1ec, GetPlayerCreature() at 0x424700.
 * - Math/AI helpers: SegmentSegmentDistSq (0x5d62a0), CVector operator- (0x402ce0), VectorLength (0x5c09a0), CCreatureAI::GetCurrentActionID (0x4d95a0), CCreature::AddAction (0x479c90).
 * 
 * Algorithm & Side Effects:
 * 1. Early guards: aborts if camera, player creature, visual object, or primary model part (0xff) is null.
 * 2. Fade override check: if m_bFadeOverride != 0, clears it once part 0xff alpha equals m_fBaseAlpha, then returns.
 * 3. Cutscene check: if m_uCutsceneMode > 0, restores parts 0xff and 0xfe to m_fBaseAlpha whenever part 0xff alpha < m_fBaseAlpha, then returns.
 * 4. Proximity test: computes squared segment-to-segment distance between (camera, player) and (creature feet, creature head) via SegmentSegmentDistSq.
 *    - If fDistSq < GetFadeRadius()^2 and m_fBaseAlpha > 0.4f: sets alpha = ((m_fBaseAlpha - 0.4f) / fFadeRadSq) * fDistSq + 0.4f on parts 0xff and 0xfe. If direct distance to the player is also < GetFadeRadius() and current AI action != 6, queues action 6 (group 0xffff, anim 0x161, speed 1.0f, duration 1.0f, loop 1).
 *    - Otherwise: restores parts 0xff and 0xfe to m_fBaseAlpha if currently faded below m_fBaseAlpha.
 * 
 * Compiler Codegen Notes:
 * Compiled under MSVC 7.1 /O2 (0x40 stack frame, zero SEH). Giving CVector a trivial default constructor CVector() {} makes it non-POD so MSVC passes operator-'s hidden return buffer directly into VectorLength without an extra 12-byte stack temporary, matching all 316 instructions exactly.
 */

typedef int BOOL;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CVector {
    float x, y, z;
    CVector() {}
};

CVector __cdecl operator-(const CVector& a, const CVector& b);
float __cdecl VectorLength(const CVector& v);
extern "C" float __cdecl SegmentSegmentDistSq(const CVector* pA0, const CVector* pA1, const CVector* pB0, const CVector* pB1, float* pOutS, float* pOutT);

class CModelPart {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void VFunc42() {}
    virtual void VFunc43() {}
    virtual void VFunc44() {}
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual void VFunc48() {}
    virtual void VFunc49() {}
    virtual void VFunc50() {}
    virtual void VFunc51() {}
    virtual void VFunc52() {}
    virtual void VFunc53() {}
    virtual void VFunc54() {}
    virtual void VFunc55() {}
    virtual void VFunc56() {}
    virtual void VFunc57() {}
    virtual void VFunc58() {}
    virtual void VFunc59() {}
    virtual void VFunc60() {}
    virtual void VFunc61() {}
    virtual void VFunc62() {}
    virtual void VFunc63() {}
    virtual void VFunc64() {}
    virtual void VFunc65() {}
    virtual void VFunc66() {}
    virtual void VFunc67() {}
    virtual void VFunc68() {}
    virtual void SetAlpha(float fAlpha);
    virtual float GetAlpha();
};

class CVisualObject {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual CModelPart* GetModelPart(int nPartID);
};

class CCamera {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void GetPosition(CVector* pOut);
};

struct CCreatureAI {
    int GetCurrentActionID();
};

struct CCreatureAppearance {
    float GetHeight();
};

class CCreature {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual CCreatureAI* GetAI();
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void VFunc42() {}
    virtual void VFunc43() {}
    virtual void VFunc44() {}
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual void VFunc48() {}
    virtual void VFunc49() {}
    virtual void VFunc50() {}
    virtual CVisualObject* GetVisual();
    virtual void VFunc52() {}
    virtual void VFunc53() {}
    virtual void VFunc54() {}
    virtual float GetFadeRadius();

    void UpdateCameraFade();
    void AddAction(int nActionID, int nGroupID,
                   int nT1, void* pA1, int nT2, void* pA2,
                   int nT3, void* pA3, int nT4, void* pA4,
                   int nT5, void* pA5, int nT6, void* pA6,
                   int nT7, void* pA7, int nT8, void* pA8,
                   int nT9, void* pA9, int nT10, void* pA10,
                   int nT11, void* pA11, int nT12, void* pA12);

    uint8_t m_pad004[0x40];
    CVector m_vPos;
    uint8_t m_pad050[0x4d4];
    CCreatureAppearance* m_pAppearance;
    uint8_t m_pad528[0x220];
    int m_bFadeOverride;
    uint8_t m_pad74c[0x44];
    float m_fBaseAlpha;
};

struct CModuleManager {
    uint8_t m_pad000[0x124];
    CCamera* m_pCamera;
    uint8_t m_pad128[0xc4];
    uint32_t m_uCutsceneMode;

    CCreature* GetPlayerCreature();
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CModuleManager* m_pModuleMgr;
};

extern CAppManager* g_pAppManager;

void CCreature::UpdateCameraFade() {
    CModuleManager* pModMgr = g_pAppManager->m_pModuleMgr;
    if (pModMgr->m_pCamera == 0) {
        return;
    }
    if (pModMgr->GetPlayerCreature() == 0) {
        return;
    }
    if (GetVisual() == 0) {
        return;
    }
    if (GetVisual()->GetModelPart(0xff) == 0) {
        return;
    }

    if (m_bFadeOverride != 0) {
        if (GetVisual()->GetModelPart(0xff)->GetAlpha() == m_fBaseAlpha) {
            m_bFadeOverride = 0;
        }
        return;
    }

    CModuleManager* pMod2 = g_pAppManager->m_pModuleMgr;
    if (pMod2->m_uCutsceneMode > 0) {
        if (GetVisual()->GetModelPart(0xff)->GetAlpha() < m_fBaseAlpha) {
            GetVisual()->GetModelPart(0xff)->SetAlpha(m_fBaseAlpha);
            if (GetVisual()->GetModelPart(0xfe) != 0) {
                GetVisual()->GetModelPart(0xfe)->SetAlpha(m_fBaseAlpha);
            }
        }
        return;
    }

    CVector vCamPos;
    pMod2->m_pCamera->GetPosition(&vCamPos);
    CVector vPlayerPos = g_pAppManager->m_pModuleMgr->GetPlayerCreature()->m_vPos;
    CVector vHeadPos = m_vPos;
    vHeadPos.z += m_pAppearance->GetHeight();

    float fDistSq = SegmentSegmentDistSq(&vCamPos, &vPlayerPos, &m_vPos, &vHeadPos, 0, 0);
    float fFadeRadSq = GetFadeRadius() * GetFadeRadius();
    if (fDistSq < fFadeRadSq) {
        if (m_fBaseAlpha > 0.4f) {
            float fAlpha = ((m_fBaseAlpha - 0.4f) / fFadeRadSq) * fDistSq + 0.4f;
            GetVisual()->GetModelPart(0xff)->SetAlpha(fAlpha);
            if (GetVisual()->GetModelPart(0xfe) != 0) {
                GetVisual()->GetModelPart(0xfe)->SetAlpha(fAlpha);
            }
            float fPlayerDist = VectorLength(m_vPos - g_pAppManager->m_pModuleMgr->GetPlayerCreature()->m_vPos);
            if (GetFadeRadius() > fPlayerDist) {
                if (GetAI()->GetCurrentActionID() != 6) {
                    float fSpeed = 1.0f;
                    float fDur = 1.0f;
                    int nAnim = 0x161;
                    int nLoop = 1;
                    AddAction(6, 0xffff, 1, &nAnim, 2, &fSpeed, 2, &fDur, 1, &nLoop,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                }
            }
        }
    } else {
        if (GetVisual()->GetModelPart(0xff)->GetAlpha() < m_fBaseAlpha) {
            GetVisual()->GetModelPart(0xff)->SetAlpha(m_fBaseAlpha);
            if (GetVisual()->GetModelPart(0xfe) != 0) {
                GetVisual()->GetModelPart(0xfe)->SetAlpha(m_fBaseAlpha);
            }
        }
    }
}
