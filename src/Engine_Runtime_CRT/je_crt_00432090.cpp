// Function: je_crt_00432090
// Address:  0x00432090 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:19:28.623Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00432090
/*
 * Notes:
 * Subsystem: Animation keyframe track accessor (Engine_Runtime_CRT / CAnimTrack).
 * Role: CAnimTrack::GetKeyTime(int nIndex) retrieves the floating-point timestamp of keyframe nIndex from the track's backing data table, returning -1.0f if the index is out of bounds or no keys exist.
 * Parameters and struct layout:
 * - this (ecx): CAnimTrack instance with virtual GetKeyCount() at vtable +0x1C and m_pOwner (+0x4C) pointing to CAnimTrackOwner.
 * - Pointer chain: CAnimTrackOwner::m_pHolder (+0x48) -> CAnimTrackHolder::m_pData (+0x04) -> CAnimTrackData (m_pKeyTimes at +0x13C, m_nKeyCount at +0x140).
 * - nIndex ([esp+0x04]): zero-based keyframe index.
 * Algorithm and edge cases:
 * Initializes fResult = -1.0f (0xBF800000) on the stack. If nIndex >= 0 and nIndex < GetKeyCount(), resolves GetTrackData() through the null-checked m_pOwner -> m_pHolder -> m_pData chain and checks m_nKeyCount (+0x140) > 0; if positive, re-resolves GetTrackData() and loads m_pKeyTimes[nIndex] onto x87 ST(0). Otherwise returns fResult (-1.0f).
 * Modding hooks and codegen details:
 * Animation-timing and cutscene mods can inspect keyframe timestamp arrays at CAnimTrackData+0x13C. MSVC 7.1 spills -1.0f into a 4-byte local stack slot via `push ecx` / `mov [esp+0x8], 0xbf800000` and duplicates the `fld [ecx+edi*4]` epilogue across both arms of the second inlined GetTrackData() null check.
 */

#include "je_common.h"

struct CAnimTrackData {
    unsigned char m_pad00[0x13c];
    float* m_pKeyTimes;
    int m_nKeyCount;
};

struct CAnimTrackHolder {
    unsigned char m_pad00[0x4];
    CAnimTrackData* m_pData;
};

struct CAnimTrackOwner {
    unsigned char m_pad00[0x48];
    CAnimTrackHolder* m_pHolder;
};

class CAnimTrack {
public:
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void vfn0c();
    virtual void vfn10();
    virtual void vfn14();
    virtual void vfn18();
    virtual int GetKeyCount();

    unsigned char m_pad04[0x48];
    CAnimTrackOwner* m_pOwner;

    inline CAnimTrackData* GetTrackData() const {
        if (m_pOwner != 0 && m_pOwner->m_pHolder != 0) {
            return m_pOwner->m_pHolder->m_pData;
        }
        return 0;
    }

    float GetKeyTime(int nIndex);
};

float CAnimTrack::GetKeyTime(int nIndex) {
    float fResult = -1.0f;
    if (nIndex >= 0 && nIndex < GetKeyCount()) {
        if (GetTrackData()->m_nKeyCount > 0) {
            fResult = GetTrackData()->m_pKeyTimes[nIndex];
        }
    }
    return fResult;
}
