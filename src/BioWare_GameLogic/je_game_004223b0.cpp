// Function: je_game_004223b0
// Address:  0x004223b0 (1061 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:25:55.360Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004223b0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall camera input and auto-alignment update method (VA 0x004223B0, 1061 bytes, 280 instructions, ret 0x10, 0x38-byte local frame) on the player camera controller object. First checks whether the global client app, its input subsystem (+0xB4), and active input device (vtable +0x00) exist and whether key/action 0x3D is active, returning early if blocked or if controller fields +0x38 or +0x3C (camera target) are null. Reads raw turn axes from the input sample struct (+0x38 turnX, +0x54 turnY), fetches the controlled player creature via [g_pClientApp+0xA0], optionally scales turnX by 0.325f when [g_pClientApp+0x3C] is non-zero, and shifts previous/current turn history (+0xAC/+0xB0 -> +0xB4/+0xB8). Sets the active camera input flag and, when action 0x2C is not held, resets cursor state if none of actions 0x07/0x51/0x57 are pressed and recenters the Win32 cursor via USER32!SetCursorPos(screenWidth >> 1, screenHeight >> 1) when cursor locking and [g_pClientApp+0x5CC] are enabled. In auto-align mode (+0xFC == 1 with valid target ID or mode == 2), cancels auto-align (+0xFC = 0) if any turn/move input is non-zero; otherwise computes flattened XY unit vectors from camera target (vtable +0xAC) to player (+0x44) and either player orientation (mode 2) or player-to-target vector (mode 1), evaluates the signed angle via acos(dot) * 57.29578f - [+0xBC] and 2D cross product, drives full-speed turnX = +/-1.0f beyond 45 deg (30 deg in mode 2), or applies fine yaw adjustment when below [+0xC0] * [+0xBC]. Finally submits (turnX, turnY) to ApplyCameraInput and updates movement (+0xE4) and strafing (+0xEC) state flags from fMoveX/fMoveY. Matching key: non-trivial Vec3 default constructor enables MSVC 2003 RVO on vToPlayer (exact 0x38 frame), and binding local pWorld before GetObjectById aligns the x86 scratch register allocation across L127..L244.
 */

#include "je_common.h"
#include <math.h>

extern "C" __declspec(dllimport) int __stdcall SetCursorPos(int X, int Y);

struct Vec3 {
    float x, y, z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}

    void Normalize();
};

extern Vec3 __cdecl operator-(const Vec3 &a, const Vec3 &b);

struct InputDevice {
    virtual InputDevice *GetActiveDevice();
    int CheckKey(int keyCode);
};

struct GameObject {
    uint8_t pad00[0x44];
    Vec3 m_vPosition;
    const Vec3 &GetPosition();
    const Vec3 &GetOrientation();

};

struct WorldManager {
    GameObject *GetPlayer();
    GameObject *GetObjectById(uint32_t *pId);
};

struct ClientApp {
    uint8_t pad00[0x3c];
    int32_t m_bDampenTurn;
    uint8_t pad40[0x60];
    WorldManager *m_pWorld;
    uint8_t padA4[0x10];
    InputDevice *m_pInput;
    uint8_t padB8[0x514];
    int32_t m_bCenterCursorEnabled;
};

struct InputSample {
    uint8_t pad00[0x38];
    float m_fTurnX;
    uint8_t pad3C[0x18];
    float m_fTurnY;
};

struct CameraTarget {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual Vec3 GetPosition();
};

struct CursorHelper {
    void ResetCursorState();
};

struct PlayerCreature : public GameObject {
    void GetTargetObjectId(uint32_t *pOutId);
};

extern ClientApp *g_pClientApp;
extern int32_t g_bCameraInputActive;
extern int32_t g_bLockMouseToCenter;
extern uint32_t g_nScreenWidth;
extern uint32_t g_nScreenHeight;
extern uint32_t g_nInvalidObjectId;
extern CursorHelper g_CursorHelper;

struct CameraController {
    uint8_t pad00[0x38];
    void *m_pField38;
    CameraTarget *m_pCameraTarget;
    uint8_t pad40[0x6c];
    float m_fCurTurnX;
    float m_fCurTurnY;
    float m_fPrevTurnX;
    float m_fPrevTurnY;
    float m_fAngleTolerance;
    float m_fAngleToleranceScale;
    uint8_t padC4[0x20];
    int32_t m_bMoving;
    uint32_t padE8;
    int32_t m_bStrafing;
    uint8_t padF0[0x0c];
    int32_t m_nAutoAlignMode;

    void AdjustYaw(float fAngle);
    void ApplyCameraInput(float fTurnX, float fTurnY);
    void sub_004223b0(float fMoveX, float fMoveY, InputSample *pSample, float fDeltaTime);
};

void CameraController::sub_004223b0(float fMoveX, float fMoveY, InputSample *pSample, float fDeltaTime) {
    InputDevice *pInput;
    if (g_pClientApp != 0 && (pInput = g_pClientApp->m_pInput) != 0 && pInput->GetActiveDevice() != 0) {
        InputDevice *pDev = g_pClientApp->m_pInput->GetActiveDevice();
        if (pDev->CheckKey(0x3d) != 0) {
            return;
        }
    }
    if (m_pField38 == 0 || m_pCameraTarget == 0) {
        return;
    }

    float fTurnX = pSample->m_fTurnX;
    float fTurnY = pSample->m_fTurnY;
    PlayerCreature *pPlayer = (PlayerCreature *)g_pClientApp->m_pWorld->GetPlayer();

    if (g_pClientApp->m_bDampenTurn != 0) {
        fTurnX *= 0.325f;
    }

    m_fPrevTurnX = m_fCurTurnX;
    m_fPrevTurnY = m_fCurTurnY;
    m_fCurTurnX = fTurnX;
    m_fCurTurnY = fTurnY;

    InputDevice *pInputCheck = g_pClientApp->m_pInput;
    g_bCameraInputActive = 1;
    if (pInputCheck->CheckKey(0x2c) == 0) {
        if (g_pClientApp->m_pInput->CheckKey(0x7) == 0 &&
            g_pClientApp->m_pInput->CheckKey(0x51) == 0 &&
            g_pClientApp->m_pInput->CheckKey(0x57) == 0) {
            g_CursorHelper.ResetCursorState();
        }
        if (g_bLockMouseToCenter != 0 && g_pClientApp->m_bCenterCursorEnabled != 0) {
            SetCursorPos(g_nScreenWidth >> 1, g_nScreenHeight >> 1);
        }
    }

    uint32_t nTargetId;
    pPlayer->GetTargetObjectId(&nTargetId);

    if ((m_nAutoAlignMode == 1 && nTargetId != g_nInvalidObjectId) || m_nAutoAlignMode == 2) {
        if (fTurnX == 0.0f && fTurnY == 0.0f && fMoveX == 0.0f && fMoveY == 0.0f) {
            WorldManager *pWorld = g_pClientApp->m_pWorld;
            GameObject *pTarget = pWorld->GetObjectById(&nTargetId);
            if (pTarget != 0 || m_nAutoAlignMode == 2) {
                Vec3 vToPlayer = pPlayer->m_vPosition - m_pCameraTarget->GetPosition();
                vToPlayer.z = 0.0f;
                vToPlayer.Normalize();

                Vec3 vDir;
                if (m_nAutoAlignMode == 2) {
                    vDir = pPlayer->GetOrientation();
                } else {
                    vDir = pTarget->GetPosition() - pPlayer->m_vPosition;
                }
                vDir.z = 0.0f;
                vDir.Normalize();

                float fDot = vToPlayer.x * vDir.x + vToPlayer.y * vDir.y;
                float fThreshold = 45.0f;
                if (m_nAutoAlignMode == 2) {
                    fThreshold = 30.0f;
                }
                float fCross = vToPlayer.x * vDir.y - vToPlayer.y * vDir.x;
                float fAngle = (float)acos((double)fDot) * 57.29578f - m_fAngleTolerance;
                if (fAngle > fThreshold) {
                    if (fCross < 0.0f) {
                        fTurnX = 1.0f;
                    } else {
                        fTurnX = -1.0f;
                    }
                } else if (fAngle < m_fAngleToleranceScale * m_fAngleTolerance) {
                    if (fCross >= 0.0f) {
                        fAngle *= -1.0f;
                    }
                    AdjustYaw(fAngle);
                }
            }
        } else {
            m_nAutoAlignMode = 0;
        }
    }

    ApplyCameraInput(fTurnX, fTurnY);

    if (fMoveX != 0.0f || fMoveY != 0.0f) {
        m_bMoving = 1;
        if (fMoveY != 0.0f) {
            m_bStrafing = 1;
        } else {
            m_bStrafing = 0;
        }
    } else {
        m_bMoving = 0;
        m_bStrafing = 0;
    }
}
