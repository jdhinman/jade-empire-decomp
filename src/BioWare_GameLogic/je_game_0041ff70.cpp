// Function: je_game_0041ff70
// Address:  0x0041ff70 (366 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:19:52.589Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041ff70
/*
 * Notes:
 * CCameraController::ResetState resets camera tracking, smoothing, zoom, and velocity fields to their default baseline values, clamps the configured field of view into `[82.0f, 102.5f]`, and synchronizes target/current height with the attached target entity.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CCameraController*`, in `ecx`/`esi`): holds `CCameraTarget* m_pTarget` at `+0x38`, `m_nField40` at `+0x40`, `CVector m_vOffset` at `+0x60`, active flags `m_bFlag84`/`m_bFlag88` at `+0x84`/`+0x88`, yaw/pitch targets and currents at `+0x8c..+0x98`, `m_nState9C` at `+0x9c`, `m_fFov` at `+0xa0`, `m_fSensitivity` at `+0xa8`, reset accumulators `+0xac..+0xb8`, `m_fZoomScale` at `+0xbc`, `m_fTargetHeight`/`m_fCurrentHeight` at `+0xc4`/`+0xc8`, `m_fBlendRate` at `+0xdc`, smoothing state `+0xe0..+0xf8`, and `CVector m_vVelocity` at `+0x100`.
 * - `g_pAppManager` (`0x76c924`): supplies integer camera option at `+0x7c4`, converted via `fild` to `m_fSensitivity`.
 * 
 * Algorithm & Side Effects:
 * Zeroes accumulators `+0xac..+0xb8`, converts `g_pAppManager->m_nCameraOption` to float at `+0xa8`, clamps `m_fFov` to `[82.0f, 102.5f]`, snaps pitch/yaw current values to targets, enables flags `+0x84`/`+0x88`, queries `m_pTarget->GetPosition(vPos)` (vtable `+0xac`) to initialize both `+0xc4` and `+0xc8` to `vPos.z`, clears state fields `+0x40` and `+0xe0..+0xf8`, resets `m_vOffset` and `m_vVelocity` to `(0, 0, 0)`, and sets `m_fBlendRate = 0.1f`, `m_bActiveF0 = 1`, and `m_fZoomScale = 1.0f`.
 * 
 * Codegen Notes:
 * Using `void GetPosition(CVector&)` with an uninitialized default `CVector()` and placing `m_vOffset = CVector(0,0,0)` between `m_nFieldEC` and `m_nFieldF8` matches all 75 instructions and stack slots at 100%.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CAppManager {
public:
    int m_nPad0[497];
    int m_nCameraOption;
};

extern CAppManager* g_pAppManager;

class CCameraTarget {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual void VSlot3();
    virtual void VSlot4();
    virtual void VSlot5();
    virtual void VSlot6();
    virtual void VSlot7();
    virtual void VSlot8();
    virtual void VSlot9();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void GetPosition(CVector& vOut);
};

class CCameraController {
public:
    int m_nPad0[14];
    CCameraTarget* m_pTarget;
    int m_nPad3C;
    int m_nField40;
    int m_nPad44[7];
    CVector m_vOffset;
    int m_nPad6C[6];
    int m_bFlag84;
    int m_bFlag88;
    float m_fYawTarget;
    float m_fYawCurrent;
    float m_fPitchTarget;
    float m_fPitchCurrent;
    int m_nState9C;
    float m_fFov;
    int m_nPadA4;
    float m_fSensitivity;
    int m_nFieldAC;
    int m_nFieldB0;
    int m_nFieldB4;
    int m_nFieldB8;
    float m_fZoomScale;
    int m_nPadC0;
    float m_fTargetHeight;
    float m_fCurrentHeight;
    int m_nPadCC[4];
    float m_fBlendRate;
    int m_nFieldE0;
    int m_nFieldE4;
    int m_nFieldE8;
    int m_nFieldEC;
    int m_bActiveF0;
    int m_nFieldF4;
    int m_nFieldF8;
    int m_nPadFC;
    CVector m_vVelocity;

    void ResetState();
};

void CCameraController::ResetState() {
    m_nFieldB8 = 0;
    m_nFieldB4 = 0;
    m_nFieldB0 = 0;
    m_nFieldAC = 0;
    m_fSensitivity = (float)g_pAppManager->m_nCameraOption;

    if (m_fFov < 82.0f) {
        m_fFov = 82.0f;
    } else if (m_fFov > 102.5f) {
        m_fFov = 102.5f;
    }

    m_fPitchCurrent = m_fPitchTarget;
    m_fYawCurrent = m_fYawTarget;
    m_nState9C = 0;
    m_bFlag84 = 1;
    m_bFlag88 = 1;
    m_nFieldF4 = 0;

    CVector vPos;
    m_pTarget->GetPosition(vPos);
    m_fTargetHeight = vPos.z;
    m_fCurrentHeight = m_fTargetHeight;

    m_nField40 = 0;
    m_nFieldE0 = 0;
    m_nFieldE4 = 0;
    m_nFieldE8 = 0;
    m_nFieldEC = 0;
    m_vOffset = CVector(0.0f, 0.0f, 0.0f);
    m_nFieldF8 = 0;
    m_fBlendRate = 0.1f;
    m_bActiveF0 = 1;
    m_fZoomScale = 1.0f;
    m_vVelocity = CVector(0.0f, 0.0f, 0.0f);
}
