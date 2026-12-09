// Function: je_crt_00529e40
// Address:  0x00529e40 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:28:30.483Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00529e40
/*
 * Notes:
 * Advances through a GUI event track's timestamped keyframe list up to a given playback time, writing each elapsed keyframe's property value to the target control's visual style subobject.
 * 
 * Subsystem & Role:
 * Part of the Aurora GUI event scheduler (`CGuiEventTrack::ApplyKeyframesUpToTime`, `.\\cguieventscheduler.cpp`). Applies all keyframes with `m_fTime <= fTime` in sequential order, stopping at the first future keyframe.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGuiEventTrack*` with `CExoArrayList<SGuiScheduledKeyframe*> m_aKeyframes` at `+0x20` (`+0x20` count, `+0x24` capacity, `+0x28` data). Each `SGuiScheduledKeyframe` has `float m_fTime` at `+0x00` and `int m_nValue` at `+0x04`.
 * - `pControl`: `IGuiScheduledControl*` (virtual `+0x14` `GetVisualStyleA()` returning a struct with `int m_nPropertyValue` at `+0x64`; virtual `+0x18` `GetVisualStyleB()` returning a struct with `int m_nPropertyValue` at `+0x88`).
 * - `fTime` (`float`): current timeline timestamp.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `pControl` is NULL.
 * 2. Caches `nCount = m_aKeyframes.m_nCount` and loops `i = 0 .. nCount - 1`.
 * 3. Fetches `pKeyframe = m_aKeyframes[i]` (with `exobase.h:0x72b` bounds assert) and asserts `pKeyframe != NULL` (`.\\cguieventscheduler.cpp:0x402`).
 * 4. If `pKeyframe->m_fTime <= fTime`, checks `pControl->GetVisualStyleA()` and writes `m_nValue` to `+0x64`; otherwise checks `GetVisualStyleB()` and writes to `+0x88`. If `m_fTime > fTime`, breaks out of the loop.
 * 
 * Edge Cases & Invariants:
 * - Assumes keyframes are sorted ascending by `m_fTime`; stops on the first entry exceeding `fTime`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 caches `nCount` in the reused `pControl` argument stack slot (`[esp+0x10]`/`[esp+0x14]`) and emits `fld [esi]; fcomp [esp+0x18]; fnstsw ax; test ah, 0x41; jp` for the `<=` branch.
 */

struct CExoDebugAssert {
    void FailAssert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x8];
    CExoDebugAssert* m_pDebug;
};

extern CExoBaseGlobals* g_pExoBase;

struct SGuiVisualStyleA {
    unsigned char m_pad00[0x64];
    int m_nPropertyValue;
};

struct SGuiVisualStyleB {
    unsigned char m_pad00[0x88];
    int m_nPropertyValue;
};

struct IGuiScheduledControl {
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0C() = 0;
    virtual void V10() = 0;
    virtual SGuiVisualStyleA* GetVisualStyleA() = 0;
    virtual SGuiVisualStyleB* GetVisualStyleB() = 0;
};

struct SGuiScheduledKeyframe {
    float m_fTime;
    int m_nValue;
};

template <typename T>
struct CExoCheckedArray {
    int m_nCount;
    int m_nCapacity;
    T* m_pData;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->FailAssert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

class CGuiEventTrack {
public:
    unsigned char m_pad00[0x20];
    CExoCheckedArray<SGuiScheduledKeyframe*> m_aKeyframes;

    void ApplyKeyframesUpToTime(IGuiScheduledControl* pControl, float fTime);
};

void CGuiEventTrack::ApplyKeyframesUpToTime(IGuiScheduledControl* pControl, float fTime) {
    if (!pControl) {
        return;
    }

    int nCount = m_aKeyframes.m_nCount;
    for (int i = 0; i < nCount; ++i) {
        SGuiScheduledKeyframe* pKeyframe = m_aKeyframes[i];
        if (!pKeyframe) {
            g_pExoBase->m_pDebug->FailAssert(0x402, ".\\cguieventscheduler.cpp", 0);
        }
        if (pKeyframe->m_fTime <= fTime) {
            if (pControl->GetVisualStyleA()) {
                pControl->GetVisualStyleA()->m_nPropertyValue = pKeyframe->m_nValue;
            } else if (pControl->GetVisualStyleB()) {
                pControl->GetVisualStyleB()->m_nPropertyValue = pKeyframe->m_nValue;
            }
        } else {
            break;
        }
    }
}
