// Function: je_game_004d7e70
// Address:  0x004d7e70 (251 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:50:16.669Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d7e70
/*
 * Notes:
 * CClientObject::UpdateVisibilityAndModel performs a per-frame client object update: after pre-updating state, it checks whether the object lies within twice the camera's far clip distance and refreshes its animation and model on a throttled 64-bit timestamp cadence.
 * 
 * Parameters & Layout:
 * - this (ECX): CClientObject* with m_nActiveFlag (int32_t at +0x38), m_vPosition (CFloatVec3 at +0x88), m_fBoundingRadius (float at +0x94), m_nLastUpdateTime (uint64_t at +0x1F30), m_nUpdateInterval (uint64_t at +0x1F38), and m_nUpdateFrameCounter (int32_t at +0x1F40).
 * - Global CAppManager* g_pAppManager provides CClientExoApp* m_pClientExoApp at +0xA0, which holds CGameCamera* m_pCamera at +0x124 (virtual GetPosition() at vtable +0x28 returning CFloatVec3 via sret).
 * - Global uint64_t g_nCurrentGameTime holds the current 64-bit game clock.
 * 
 * Algorithm & Side Effects:
 * 1. Calls PreUpdate(); returns immediately if m_nActiveFlag < 0.
 * 2. Computes fDist = ComputeVectorLength(m_vPosition - pCamera->GetPosition()) - m_fBoundingRadius and queries camera clip distances via GetCameraClipDistances(&fNear, &fFar).
 * 3. If fFar + fFar > fDist, invokes RefreshAnimation(). Compares (m_nLastUpdateTime + m_nUpdateInterval) < g_nCurrentGameTime as 64-bit unsigned integers: when expired, updates m_nLastUpdateTime = g_nCurrentGameTime and calls UpdateModel(1); otherwise calls UpdateModel(0).
 * 4. Increments m_nUpdateFrameCounter.
 * 
 * Codegen Details:
 * Returning CFloatVec3(x - rhs.x, y - rhs.y, z - rhs.z) directly from operator- triggers return-value optimization (eliminating a 12-byte stack temporary to hit sub esp, 0x24) and evaluates z, y, x right-to-left, matching all 68 instructions identically.
 */

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CFloatVec3 operator-(const CFloatVec3& rhs) const {
        return CFloatVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

extern "C" float ComputeVectorLength(const CFloatVec3& v);
extern "C" void GetCameraClipDistances(float* pNear, float* pFar);

extern uint64_t g_nCurrentGameTime;

class CGameCamera {
public:
    virtual void Slot00() = 0;
    virtual void Slot04() = 0;
    virtual void Slot08() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot10() = 0;
    virtual void Slot14() = 0;
    virtual void Slot18() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot20() = 0;
    virtual void Slot24() = 0;
    virtual CFloatVec3 GetPosition() = 0;
};

class CClientExoApp {
public:
    uint8_t m_pad00[0x124];
    CGameCamera* m_pCamera;
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CClientObject {
public:
    uint8_t m_pad00[0x38];
    int32_t m_nActiveFlag;
    uint8_t m_pad3C[0x4C];
    CFloatVec3 m_vPosition;
    float m_fBoundingRadius;
    uint8_t m_pad98[0x1E98];
    uint64_t m_nLastUpdateTime;
    uint64_t m_nUpdateInterval;
    int32_t m_nUpdateFrameCounter;

    void PreUpdate();
    void RefreshAnimation();
    void UpdateModel(int32_t bFullUpdate);
    void UpdateVisibilityAndModel();
};

void CClientObject::UpdateVisibilityAndModel() {
    PreUpdate();
    if (m_nActiveFlag < 0) {
        return;
    }

    float fDist = ComputeVectorLength(m_vPosition - g_pAppManager->m_pClientExoApp->m_pCamera->GetPosition()) - m_fBoundingRadius;

    float fNear;
    float fFar;
    GetCameraClipDistances(&fNear, &fFar);

    if (fFar + fFar > fDist) {
        RefreshAnimation();
        if (m_nLastUpdateTime + m_nUpdateInterval < g_nCurrentGameTime) {
            m_nLastUpdateTime = g_nCurrentGameTime;
            UpdateModel(1);
        } else {
            UpdateModel(0);
        }
    }

    ++m_nUpdateFrameCounter;
}
