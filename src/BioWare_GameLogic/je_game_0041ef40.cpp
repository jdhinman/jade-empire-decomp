// Function: je_game_0041ef40
// Address:  0x0041ef40 (827 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:48:11.259Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041ef40
/*
 * Notes:
 * CCamera::UpdateFirstPersonLook(int nArg1, int nArg2, float fDeltaX, float fDeltaY, int nArg5) (0x0041ef40, 827 bytes) updates first-person mouse-look camera pitch/yaw and synchronizes the controlled creature's facing direction and render-node orientation in Jade Empire: Special Edition.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CCamera*): +0x3c m_pCameraNode (CCameraNode*, vtable +0xa0 SetOrientation(CQuaternion)), +0x40 m_fPitch (clamped to [60.0f, 120.0f] degrees), +0x44 m_fYaw (wrapped to (-180.0f, 180.0f)), +0x48 m_fPrevDeltaX, +0x4c m_fPrevDeltaY (previous frame mouse deltas for 2-frame smoothing).
 * - fDeltaX (+0x0c), fDeltaY (+0x10): raw mouse-axis movement deltas for the current frame.
 * - Globals: g_InputManager (0x75b528), g_bCenterMouse (0x75ecdc), g_pWindowState (0x76ea40, +0x5cc active flag), g_nScreenWidth/Height (0x76ea50/0x76ea54), g_vUpAxis (0x75d0e4), g_pClientExoApp (0x76c924, +0xa0 m_pInternal).
 * 
 * Algorithm & Side Effects:
 * 1. Polls g_InputManager.Update() (0x51c370) and, if mouse-centering and window focus are active, recenters the Win32 pointer via SetPointerPos(width >> 1, height >> 1).
 * 2. Averages current and previous mouse deltas (0.5f) scaled by 1/3 (0.33333334f) and clamps each delta to [-89.5f, 89.5f], saves current deltas, updates and wraps m_fYaw in [-180, 180], and updates and clamps m_fPitch in [60, 120].
 * 3. Builds an orientation quaternion via EulerToQuaternion(m_fYaw, m_fPitch, 0.0f) (0x5c4cc0), rotates -g_vUpAxis to obtain the world-space look vector, updates the controlled creature's facing (0x4bf770 at 360 deg/s and vtable +0x74 -> 0x418670), and applies the orientation to m_pCameraNode->SetOrientation.
 * 
 * Modding Hooks:
 * - Widening the pitch clamp constants (60.0f / 120.0f at 0x41f047 / 0x41f062) or sensitivity factor (1/3 at 0x6e3764) unlocks full vertical look range and custom first-person mouse sensitivity.
 */

struct CVector {
    float x;
    CVector() {}
    float y;
    float z;

    __forceinline CVector operator-() const {
        CVector r;
        r.x = -x;
        r.y = -y;
        r.z = -z;
        return r;
    }
};

struct CQuaternion {
    float w;
    CQuaternion() {}
    float x;
    float y;
    float z;

    __forceinline void RotateVector(const CVector& v, CVector& r) const {
        if (w == 1.0f || w == -1.0f) {
            r = v;
        } else {
            float xx = x * x;
            float yy = y * y;
            float zz = z * z;
            float xy = y * x;
            float xz = z * x;
            float xw = w * x;
            float yz = z * y;
            float yw = y * w;
            float zw = z * w;

            r.x = 2.0f * ((yw + xz) * v.z - (zz + yy) * v.x + (xy - zw) * v.y) + v.x;
            r.y = 2.0f * ((yz - xw) * v.z - (zz + xx) * v.y + (zw + xy) * v.x) + v.y;
            r.z = 2.0f * ((yz + xw) * v.y - (yy + xx) * v.z + (xz - yw) * v.x) + v.z;
        }
    }
};

extern CQuaternion EulerToQuaternion(float fYaw, float fPitch, float fRoll); // 0x5c4cc0

struct CInputManager {
    void Update(); // 0x51c370
};

struct CWindowState {
    unsigned char m_pad00[0x5cc];
    int m_bActive; // +0x5cc
};

extern "C" __declspec(dllimport) int __stdcall SetPointerPos(int X, int Y); // 0x6e125c

extern CInputManager g_InputManager;     // 0x75b528
extern int g_bCenterMouse;               // 0x75ecdc
extern CWindowState* g_pWindowState;     // 0x76ea40
extern unsigned int g_nScreenWidth;      // 0x76ea50
extern unsigned int g_nScreenHeight;     // 0x76ea54
extern CVector g_vUpAxis;                // 0x75d0e4

struct CCameraFacingHelper {
    void SetFacingDirection(const CVector& vDir); // 0x418670
};

struct CControlledCreature {
    void SetFacing(CVector vDir, int bImmediate, int bFlag, float fRate); // 0x4bf770
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70();
    virtual CCameraFacingHelper* GetFacingHelper(); // +0x74
};

struct CClientExoAppInternal {
    CControlledCreature* GetControlledCreature(); // 0x424700
};

struct CClientExoApp {
    unsigned char m_pad00[0xa0];
    CClientExoAppInternal* m_pInternal; // +0xa0
    inline CClientExoAppInternal* GetInternal() { return m_pInternal; }
};

extern CClientExoApp* g_pClientExoApp; // 0x76c924

struct CCameraNode {
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual CQuaternion SetOrientation(CQuaternion qOrient); // +0xa0
};

struct CCamera {
    unsigned char m_pad00[0x3c];
    CCameraNode* m_pCameraNode; // +0x3c
    float m_fPitch;             // +0x40
    float m_fYaw;               // +0x44
    float m_fPrevDeltaX;        // +0x48
    float m_fPrevDeltaY;        // +0x4c

    void UpdateFirstPersonLook(int nArg1, int nArg2, float fDeltaX, float fDeltaY, int nArg5);
};

void CCamera::UpdateFirstPersonLook(int nArg1, int nArg2, float fDeltaX, float fDeltaY, int nArg5)
{
    g_InputManager.Update();
    if (g_bCenterMouse && g_pWindowState->m_bActive) {
        SetPointerPos(g_nScreenWidth >> 1, g_nScreenHeight >> 1);
    }

    float fPitchDelta = (fDeltaY + m_fPrevDeltaY) * 0.5f;
    fPitchDelta /= 3.0f;
    if (fPitchDelta < -89.5f) {
        fPitchDelta = -89.5f;
    } else if (fPitchDelta > 89.5f) {
        fPitchDelta = 89.5f;
    }

    float fYawDelta = (fDeltaX + m_fPrevDeltaX) * 0.5f;
    fYawDelta /= 3.0f;
    if (fYawDelta < -89.5f) {
        fYawDelta = -89.5f;
    } else if (fYawDelta > 89.5f) {
        fYawDelta = 89.5f;
    }

    m_fPrevDeltaY = fDeltaY;
    m_fPrevDeltaX = fDeltaX;

    m_fYaw -= fYawDelta;
    if (m_fYaw >= 180.0f) {
        m_fYaw -= 360.0f;
    } else if (m_fYaw <= -180.0f) {
        m_fYaw += 360.0f;
    }

    m_fPitch -= fPitchDelta;
    if (m_fPitch < 60.0f) {
        m_fPitch = 60.0f;
    } else if (m_fPitch > 120.0f) {
        m_fPitch = 120.0f;
    }

    CQuaternion qRot = EulerToQuaternion(m_fYaw, m_fPitch, 0.0f);
    CVector vNeg;
    vNeg.x = -g_vUpAxis.x;
    vNeg.y = -g_vUpAxis.y;
    vNeg.z = -g_vUpAxis.z;
    CVector vLookDir;
    qRot.RotateVector(vNeg, vLookDir);

    g_pClientExoApp->GetInternal()->GetControlledCreature()->SetFacing(vLookDir, 1, 0, 360.0f);
    g_pClientExoApp->GetInternal()->GetControlledCreature()->GetFacingHelper()->SetFacingDirection(vLookDir);

    m_pCameraNode->SetOrientation(EulerToQuaternion(m_fYaw, m_fPitch, 0.0f));
}
