// Function: je_crt_005147b0
// Address:  0x005147b0 (464 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:32:52.000Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005147b0
/*
 * Notes:
 * Updates the screen-space positions of all map pin widgets on a CGuiWorldMap panel (Engine_Runtime_CRT.cpp) from their normalized [0..1] map coordinates and animates each pin to its new rect over fDuration.
 * 
 * Parameters & Layout:
 * - __thiscall member function taking (SGuiRect rcMap, float fDuration) by value (20 bytes total, ret 0x14).
 * - CGuiWorldMap:
 *   - SGuiRect m_rcMapBounds at +0x04 (x, y, w, h).
 *   - CCheckedArray<SMapPinEntry> m_aPins at +0xa84 (count at +0xa84, data at +0xa8c; stride 0x1f0; SGuiRect m_rcExtent at +0x04, Vector2* m_pNormalizedPos at +0x4c, CPinAnimator m_animator at +0x54).
 *   - int m_bFlipCoordinates at +0xa90.
 * 
 * Algorithm & Side Effects:
 * 1. Snapshots m_aPins.m_nCount and m_rcMapBounds before the loop.
 * 2. For each pin i in [0, nCount), copies its current SGuiRect m_rcExtent into rcTarget, converts its normalized Vector2 (x, y) into pixel coordinates:
 *    - nX = nMapX + (int)((float)nMapWidth * pPos->x)
 *    - nY = nMapY + (nMapHeight - (int)((float)nMapHeight * pPos->y))
 * 3. If m_bFlipCoordinates != 0, mirrors (nX, nY) relative to (rcBounds.w, rcBounds.h).
 * 4. Updates rcTarget.x/y and calls m_aPins[i].m_animator.AnimateRect(&m_aPins[i].m_rcExtent, &rcTarget, 0, fDuration, 0) (0x52a300).
 */

#include "je_common.h"

struct CDebugLog {
    void LogAssert(int nLine, const char* szFile, const char* szMessage);
};

struct CDebugSystem {
    unsigned char m_pad00[0x8];
    CDebugLog* m_pLog;
};

extern CDebugSystem* g_pDebugSystem;

struct SGuiRect {
    int x, y, w, h;
};

struct CPinAnimator {
    void AnimateRect(SGuiRect* pStart, SGuiRect* pEnd, int nMode, float fDuration, int bFlag);
};

struct SMapPinEntry {
    unsigned char m_pad00[0x4];
    SGuiRect m_rcExtent;
    unsigned char m_pad14[0x38];
    Vector2* m_pNormalizedPos;
    unsigned char m_pad50[0x4];
    CPinAnimator m_animator;
    unsigned char m_pad55[0x19b];
};

template <typename T>
struct CCheckedArray {
    int m_nCount;
    int m_nAlloc;
    T* m_pData;

    __forceinline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pDebugSystem->m_pLog->LogAssert(0x72b, "../commoninclude\\exobase.h", NULL);
        }
        return m_pData[nIndex];
    }
};

class CGuiWorldMap {
public:
    unsigned char m_pad00[0x4];
    SGuiRect m_rcMapBounds;
    unsigned char m_pad14[0xa70];
    CCheckedArray<SMapPinEntry> m_aPins;
    int m_bFlipCoordinates;

    void UpdatePinPositions(SGuiRect rcMap, float fDuration);
};

void CGuiWorldMap::UpdatePinPositions(SGuiRect rcMap, float fDuration) {
    int nCount = m_aPins.m_nCount;
    SGuiRect rcBounds = m_rcMapBounds;
    for (int i = 0; i < nCount; i++) {
        SGuiRect rcTarget = m_aPins[i].m_rcExtent;
        Vector2* pPos = m_aPins[i].m_pNormalizedPos;
        int nX = rcMap.x + (int)((float)rcMap.w * pPos->x);
        int nY = rcMap.y + rcMap.h - (int)((float)rcMap.h * pPos->y);
        if (m_bFlipCoordinates != 0) {
            nX = rcBounds.w - nX;
            nY = rcBounds.h - nY;
        }
        rcTarget.x = nX;
        rcTarget.y = nY;
        m_aPins[i].m_animator.AnimateRect(&m_aPins[i].m_rcExtent, &rcTarget, 0, fDuration, 0);
    }
}
