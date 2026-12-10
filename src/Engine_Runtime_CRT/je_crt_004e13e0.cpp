// Function: je_crt_004e13e0
// Address:  0x004e13e0 (330 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:53:46.324Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e13e0
/*
 * Notes:
 * CEffectManager::UpdateEffects (0x004e13e0, 330 bytes) advances an object's active and delayed BioWare Aurora gameplay effects on each simulation tick, expiring temporary effects, ticking periodic effects, and activating ready delayed effects.
 * 
 * Parameters:
 * - this (CEffectManager*, ecx): Effect list manager holding m_pOwner (+0x00), m_aActiveEffects (+0x10, CExoArrayList<CGameEffect*>), and m_aDelayedEffects (+0x34, CExoArrayList<CGameEffect*>).
 * - nDay, nTime (uint32_t, unused, ret 0x8): Standard Aurora update timestamp parameters.
 * 
 * Algorithm & Side Effects:
 * 1. Reverse-iterates m_aActiveEffects from m_nCount - 1 down to 0, re-clamping i = m_nCount and continuing if removals shrank the list below i. For each CGameEffect* pEffect, inspects the 3-bit duration subtype (pEffect->m_nDurationFlags & 0x7 at +0x0A):
 *    - If equal to g_nDurationTemporary (0x6f5608 = 1) or g_nDurationExpiring (0x6f5618 = 6), calls IsEffectExpired(pEffect) [0x004dffe0] and removes expired effects via RemoveEffectById(pEffect->m_nEffectId, 0) [0x004e09c0] using the 64-bit ID at +0x00.
 *    - Else if equal to g_nDurationPeriodicA (0x6f5614 = 5) or g_nDurationPeriodicB (0x6f561c = 7), calls IsPeriodicDue(pEffect) [0x004e0c50]; when due, invokes g_pAppManager->m_pEffectProcessor->ProcessPeriodicEffect(m_pOwner, pEffect) [0x00401280], and if the result equals g_nEffectRemoveResult (0x6f4e74 = 1), calls OnPeriodicFinished(pEffect) [0x004e0900].
 * 2. Reverse-iterates m_aDelayedEffects from m_nCount - 1 down to 0 with the same defensive re-clamp. When IsDelayedEffectReady(pEffect) [0x004dff40] returns nonzero, bounds-checks and removes index i via RemoveAt [0x00471480], clears pEffect->m_bDelayed (+0xE0) = 0, and activates the effect via ApplyEffect(pEffect, 0, 0) [0x004e0d90].
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 CSE-merges the repeated `(pEffect->m_nDurationFlags & 0x7)` comparisons directly into `mov ax, WORD PTR [esi+0xa]; and ax, 0x7` (avoiding byte-narrowing when no intermediate uint16_t local is declared), passes uint64_t m_nEffectId as hi/lo pushes, and inlines CExoArrayList::operator[] with the exobase.h:0x72B bounds assert.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef unsigned __int64 uint64_t;

class CAssertLog {
public:
    void AssertFailed(int32_t nLine, const char* szFile, int32_t nCode);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CAssertLog* m_pAssertLog;
};

extern CExoBase* g_pExoBase;

extern uint16_t g_nDurationTemporary;
extern uint16_t g_nDurationExpiring;
extern uint16_t g_nDurationPeriodicA;
extern uint16_t g_nDurationPeriodicB;
extern int32_t g_nEffectRemoveResult;

struct CGameEffect {
    uint64_t m_nEffectId;
    uint8_t m_pad08[0x02];
    uint16_t m_nDurationFlags;
    uint8_t m_pad0C[0xD4];
    int32_t m_bDelayed;
};

class CEffectProcessor {
public:
    int32_t ProcessPeriodicEffect(void* pOwner, CGameEffect* pEffect);
};

struct CAppManager {
    uint8_t m_pad00[0xA8];
    CEffectProcessor* m_pEffectProcessor;
};

extern CAppManager* g_pAppManager;

template <typename T>
class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pElements;

    void RemoveAt(int32_t nIdx);

    T& operator[](int32_t nIdx) {
        if (nIdx < 0 || nIdx >= m_nCount) {
            g_pExoBase->m_pAssertLog->AssertFailed(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIdx];
    }
};

class CEffectManager {
public:
    void* m_pOwner;
    uint8_t m_pad04[0x0C];
    CExoArrayList<CGameEffect*> m_aActiveEffects;
    uint8_t m_pad1C[0x18];
    CExoArrayList<CGameEffect*> m_aDelayedEffects;

    int32_t IsEffectExpired(CGameEffect* pEffect);
    int32_t IsPeriodicDue(CGameEffect* pEffect);
    void OnPeriodicFinished(CGameEffect* pEffect);
    void RemoveEffectById(uint64_t nEffectId, int32_t bFlag);
    int32_t IsDelayedEffectReady(CGameEffect* pEffect);
    void ApplyEffect(CGameEffect* pEffect, int32_t a2, int32_t a3);

    void UpdateEffects(uint32_t nDay, uint32_t nTime);
};

void CEffectManager::UpdateEffects(uint32_t nDay, uint32_t nTime) {
    for (int32_t i = m_aActiveEffects.m_nCount - 1; i >= 0; --i) {
        if (i >= m_aActiveEffects.m_nCount) {
            i = m_aActiveEffects.m_nCount;
            continue;
        }

        CGameEffect* pEffect = m_aActiveEffects[i];
        if ((pEffect->m_nDurationFlags & 0x7) == g_nDurationTemporary || (pEffect->m_nDurationFlags & 0x7) == g_nDurationExpiring) {
            if (IsEffectExpired(pEffect)) {
                RemoveEffectById(pEffect->m_nEffectId, 0);
            }
        } else if ((pEffect->m_nDurationFlags & 0x7) == g_nDurationPeriodicA || (pEffect->m_nDurationFlags & 0x7) == g_nDurationPeriodicB) {
            if (IsPeriodicDue(pEffect)) {
                void* pOwner = m_pOwner;
                if (g_pAppManager->m_pEffectProcessor->ProcessPeriodicEffect(pOwner, pEffect) == g_nEffectRemoveResult) {
                    OnPeriodicFinished(pEffect);
                }
            }
        }
    }

    for (int32_t i = m_aDelayedEffects.m_nCount - 1; i >= 0; --i) {
        if (i >= m_aDelayedEffects.m_nCount) {
            i = m_aDelayedEffects.m_nCount;
            continue;
        }

        CGameEffect* pEffect = m_aDelayedEffects[i];
        if (IsDelayedEffectReady(pEffect)) {
            if (i >= 0 && i < m_aDelayedEffects.m_nCount) {
                m_aDelayedEffects.RemoveAt(i);
            }
            pEffect->m_bDelayed = 0;
            ApplyEffect(pEffect, 0, 0);
        }
    }
}
