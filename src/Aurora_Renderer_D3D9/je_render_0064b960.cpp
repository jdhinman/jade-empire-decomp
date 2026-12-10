// Function: je_render_0064b960
// Address:  0x0064b960 (320 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:29:47.313Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064b960
/*
 * Notes:
 * UpdateEffectBlendWeight (Aurora_Renderer_D3D9.cpp, 0x0064B960) advances the active visual-effect track pointer and its scalar blend weight toward a desired target track over fDeltaTime at speed fBlendRate, supporting both instant cut transitions and smooth fade-in/fade-out curves.
 * 
 * Parameters (__stdcall, ret 0x14):
 * - ppCurrent (esp+0x4): pointer to the active CEffectTrack* slot (updated on track start, fade-out completion, or track swap).
 * - pfWeight (esp+0x8): pointer to the current blend weight float.
 * - pTarget (esp+0xC): desired target CEffectTrack* (NULL to fade out and clear).
 * - fDeltaTime (esp+0x10), fBlendRate (esp+0x14): frame delta time and blend rate whose product gives the weight step.
 * 
 * Algorithm:
 * Each CEffectTrack stores m_pDef (+0x04) whose GetBlendInfo() (0x0059D130) exposes m_bSmoothBlend (+0x90), and m_fMaxWeight (+0x68).
 * 1. *ppCurrent == NULL: if pTarget != NULL, activates pTarget and sets *pfWeight to min(fDeltaTime * fBlendRate, pTarget->m_fMaxWeight) when smooth, or pTarget->m_fMaxWeight immediately.
 * 2. pTarget == NULL: fades out *ppCurrent (subtracting fDeltaTime * fBlendRate when smooth, or zeroing immediately); clears *ppCurrent when *pfWeight <= 0.0f.
 * 3. *ppCurrent != pTarget: fades out *ppCurrent; once *pfWeight <= 0.0f, switches *ppCurrent to pTarget and initializes *pfWeight for the new track.
 * 4. *ppCurrent == pTarget: increments *pfWeight by fDeltaTime * fBlendRate, clamping to (*ppCurrent)->m_fMaxWeight.
 * 
 * Codegen notes:
 * Separating the fade-out step into a void __forceinline FadeOutWeight helper with the `<= 0.0f` check at the call site and StartTrack for track activation snaps MSVC 7.1's EBX/ESI/EDI register coloring and produces exact `test ah, 0x41; jp` branch polarities for a 100% match.
 */

class CEffectBlendInfo {
public:
    uint32_t m_pad00[0x90 / 4];
    int m_bSmoothBlend; // 0x90
};

class CEffectDefinition {
public:
    CEffectBlendInfo* GetBlendInfo();
};

class CEffectTrack {
public:
    uint32_t m_pad00;
    CEffectDefinition* m_pDef; // 0x04
    uint32_t m_pad08[(0x68 - 0x08) / 4];
    float m_fMaxWeight;        // 0x68
};

static __forceinline void FadeOutWeight(
    CEffectTrack* pTrack,
    float* pfWeight,
    float fDeltaTime,
    float fBlendRate)
{
    if (pTrack->m_pDef->GetBlendInfo()->m_bSmoothBlend != 0) {
        *pfWeight -= fDeltaTime * fBlendRate;
    } else {
        *pfWeight = 0.0f;
    }
}

static __forceinline void StartTrack(
    CEffectTrack*& pCurrent,
    float& fWeight,
    CEffectTrack* pTarget,
    float fDeltaTime,
    float fBlendRate)
{
    pCurrent = pTarget;
    if (pTarget->m_pDef->GetBlendInfo()->m_bSmoothBlend != 0) {
        float fVal = fDeltaTime * fBlendRate;
        if (fVal > pTarget->m_fMaxWeight) {
            fVal = pTarget->m_fMaxWeight;
        }
        fWeight = fVal;
    } else {
        fWeight = pTarget->m_fMaxWeight;
    }
}

void __stdcall UpdateEffectBlendWeight(
    CEffectTrack** ppCurrent,
    float* pfWeight,
    CEffectTrack* pTarget,
    float fDeltaTime,
    float fBlendRate)
{
    if (*ppCurrent == 0) {
        if (pTarget != 0) {
            StartTrack(*ppCurrent, *pfWeight, pTarget, fDeltaTime, fBlendRate);
        }
    } else if (pTarget == 0) {
        FadeOutWeight(*ppCurrent, pfWeight, fDeltaTime, fBlendRate);
        if (*pfWeight <= 0.0f) {
            *ppCurrent = 0;
        }
    } else if (*ppCurrent != pTarget) {
        FadeOutWeight(*ppCurrent, pfWeight, fDeltaTime, fBlendRate);
        if (*pfWeight <= 0.0f) {
            StartTrack(*ppCurrent, *pfWeight, pTarget, fDeltaTime, fBlendRate);
        }
    } else {
        float fVal = *pfWeight + fDeltaTime * fBlendRate;
        if (fVal > (*ppCurrent)->m_fMaxWeight) {
            fVal = (*ppCurrent)->m_fMaxWeight;
        }
        *pfWeight = fVal;
    }
}
