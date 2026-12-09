// Function: je_crt_0050f3e0
// Address:  0x0050f3e0 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:49:29.364Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050f3e0
/*
 * Notes:
 * Subsystem: Visual Effect LOD Manager (`CEffectLodManager`, `ceffectlodmanager.cpp`).
 * 
 * Role: `CEffectLodManager::TrimVisualEffects()` (`__cdecl` static method, 0 parameters) evicts the oldest visual effects from `cm_lstLodEffectData` until the active effect count `cm_nVisualEffectCount` drops to `10` or below.
 * 
 * Parameters & Key Globals / Struct Offsets:
 * - `cm_nVisualEffectCount` (`0x76cadc`): Static `int` tracking active visual effects; loop runs while `> 10` (`0xa`).
 * - `cm_bTrimming` (`0x76cae0`): Static `int` re-entrancy/active-trimming guard set to `1` before the loop and cleared to `0` on normal loop exit.
 * - `cm_lstLodEffectData` (`0x76cae4`): Static `CExoArrayList<SLodEffectData>` (`m_nNum` at `0x76cae4`, `m_nAllocated` at `0x76cae8`, `m_pElements` at `0x76caec`).
 * - `SLodEffectData` (8 bytes): `int m_nType` at `+0x0`, `CLodEffect* m_pEffect` at `+0x4`.
 * 
 * Algorithm & Side Effects:
 * 1. Sets `cm_bTrimming = 1`.
 * 2. While `cm_nVisualEffectCount > 10`:
 *    - If `cm_lstLodEffectData.GetSize() == 0`, logs an assertion at `ceffectlodmanager.cpp` line `0x5c` (`"Error: cm_nVisualEffectCount != 0, but cm_lstLodEffectData.GetSize() == 0.  mpeters"`) via `g_pExoBase->m_pDebug->AssertFailure` (`0x6531f0`) and returns immediately (leaving `cm_bTrimming == 1`).
 *    - Fetches `SLodEffectData& data = cm_lstLodEffectData[0]` (emitting the `m_nNum <= 0` half of `exobase.h` line `0x72b` bounds check).
 *    - Unregisters `data.m_pEffect` via `UnregisterEffect(pEffect)` (`0x50f160`, `__cdecl`), then calls `DestroyVisualEffect()` (`0x512230`) if `data.m_nType == 0` or `DestroyEmitterEffect()` (`0x503c00`) otherwise.
 * 3. Clears `cm_bTrimming = 0` and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` folds `0 < 0` out of `operator[](0)`, shares `test eax, eax; je ...; jg ...` between the empty-list check and bounds check, and hoists `push esi` above the `m_nType != 0` branch.
 */

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    int GetSize() const { return m_nNum; }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CLodEffect {
    void DestroyVisualEffect();
    void DestroyEmitterEffect();
};

struct SLodEffectData {
    int m_nType;
    CLodEffect* m_pEffect;
};

class CEffectLodManager {
public:
    static int cm_nVisualEffectCount;
    static int cm_bTrimming;
    static CExoArrayList<SLodEffectData> cm_lstLodEffectData;

    static void UnregisterEffect(CLodEffect* pEffect);
    static void TrimVisualEffects();
};

void CEffectLodManager::TrimVisualEffects() {
    cm_bTrimming = 1;
    while (cm_nVisualEffectCount > 10) {
        if (cm_lstLodEffectData.GetSize() == 0) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x5c,
                ".\\ceffectlodmanager.cpp",
                "Error: cm_nVisualEffectCount != 0, but cm_lstLodEffectData.GetSize() == 0.  mpeters");
            return;
        }

        SLodEffectData& data = cm_lstLodEffectData[0];
        if (data.m_nType == 0) {
            CLodEffect* pEffect = data.m_pEffect;
            UnregisterEffect(pEffect);
            pEffect->DestroyVisualEffect();
        } else {
            CLodEffect* pEffect = data.m_pEffect;
            UnregisterEffect(pEffect);
            pEffect->DestroyEmitterEffect();
        }
    }
    cm_bTrimming = 0;
}
