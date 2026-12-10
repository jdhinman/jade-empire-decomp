// Function: je_game_0041eae0
// Address:  0x0041eae0 (352 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:39:49.712Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041eae0
/*
 * Notes:
 * CCameraFollow::ComputeGroundHeight samples the walkmesh ground elevation at both a candidate camera position and the camera anchor position, blending or clamping the returned elevation according to the active height mode and handling off-walkmesh queries (-9.0f sentinel).
 * 
 * Signature & Parameters:
 * - this (ECX): CCameraFollow* holding m_pTarget (+0x3c), vertical offset parameters m_fOffset40 (+0x40), m_fOffset44 (+0x44), and m_fOffset94 (+0x94), anchor position CVector m_vAnchorPos (+0x48), int m_nHeightMode (+0x88), fallback float m_fDefaultHeight (+0xc4), and cached float m_fLastQueryHeight (+0xc8).
 * - vQueryPos (esp+0x04): const CVector& world-space query position.
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0.0f if m_pTarget is null; returns m_fDefaultHeight if g_pAppManager->m_pServerInternal or its current CArea is null.
 * 2. Samples fQueryHeight at vQueryPos and fAnchorHeight at m_vAnchorPos via CArea::GetGroundHeight(pos, 1, 0), caching fQueryHeight in m_fLastQueryHeight.
 * 3. When m_nHeightMode == 1:
 *    - If fQueryHeight != -9.0f: returns the midpoint (fAnchorHeight - fQueryHeight) * 0.5f + fQueryHeight when fQueryHeight < fAnchorHeight, else returns fQueryHeight.
 *    - If fQueryHeight == -9.0f: returns fAnchorHeight if (m_vAnchorPos.z - m_fOffset40 - m_fOffset44 - m_fOffset94) > m_fDefaultHeight, else m_fDefaultHeight.
 * 4. When m_nHeightMode != 1:
 *    - If fQueryHeight != -9.0f: returns fQueryHeight if (fQueryHeight - fAnchorHeight) > 1.0f, else fAnchorHeight.
 *    - If fQueryHeight == -9.0f: returns max(fAnchorHeight, m_fDefaultHeight).
 * 
 * Codegen Details:
 * Routing GetGroundHeight through a __forceinline CServerExoAppInternal helper hoists [ecx+0xa0] above sub esp,0xc (triggering push edi and [esp+0xc]), updating fQueryHeight before returning emits fstp/fld at L67-68, and ternary expressions on both invalid-height fallbacks reproduce all three x87 epilogues cleanly.
 */

struct CVector {
    float x, y, z;
};

class CArea {
public:
    float GetGroundHeight(CVector vPos, int bParam1, int bParam2);
};

class CServerExoAppInternal {
public:
    CArea* GetCurrentArea();
    __forceinline float GetAreaGroundHeight(const CVector& vPos, int bParam1, int bParam2) {
        return GetCurrentArea()->GetGroundHeight(vPos, bParam1, bParam2);
    }
};

class CAppManager {
public:
    int m_nPad0[40];
    CServerExoAppInternal* m_pServerInternal;
};

extern CAppManager* g_pAppManager;

class CCameraFollow {
public:
    int m_nPad0[15];
    void* m_pTarget;
    float m_fOffset40;
    float m_fOffset44;
    CVector m_vAnchorPos;
    int m_nPad54[13];
    int m_nHeightMode;
    int m_nPad8c[2];
    float m_fOffset94;
    int m_nPad98[11];
    float m_fDefaultHeight;
    float m_fLastQueryHeight;

    float ComputeGroundHeight(const CVector& vQueryPos);
};

float CCameraFollow::ComputeGroundHeight(const CVector& vQueryPos) {
    if (m_pTarget == 0) {
        return 0.0f;
    }
    if (g_pAppManager->m_pServerInternal == 0 ||
        g_pAppManager->m_pServerInternal->GetCurrentArea() == 0) {
        return m_fDefaultHeight;
    }
    float fQueryHeight = g_pAppManager->m_pServerInternal->GetAreaGroundHeight(vQueryPos, 1, 0);
    float fAnchorHeight = g_pAppManager->m_pServerInternal->GetAreaGroundHeight(m_vAnchorPos, 1, 0);
    m_fLastQueryHeight = fQueryHeight;

    if (m_nHeightMode == 1) {
        if (fQueryHeight != -9.0f) {
            if (fQueryHeight < fAnchorHeight) {
                fQueryHeight = (fAnchorHeight - fQueryHeight) * 0.5f + fQueryHeight;
            }
            return fQueryHeight;
        }
        return (m_vAnchorPos.z - m_fOffset40 - m_fOffset44 - m_fOffset94 > m_fDefaultHeight) ? fAnchorHeight : m_fDefaultHeight;
    } else {
        if (fQueryHeight != -9.0f) {
            if (fQueryHeight - fAnchorHeight > 1.0f) {
                return fQueryHeight;
            }
            return fAnchorHeight;
        }
        return (fAnchorHeight < m_fDefaultHeight) ? m_fDefaultHeight : fAnchorHeight;
    }
}
