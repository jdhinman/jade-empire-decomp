// Function: je_game_0041f450
// Address:  0x0041f450 (982 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:39:29.489Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041f450
/*
 * Notes:
 * CFreeLookCameraMode::OnExitMode exits an active free-look/aim camera mode, unlocks the camera owner, aligns the player character's facing direction (and facing controller) to the camera's forward or reverse direction depending on mode ID, and clears the mode active flag.
 * 
 * Classes & Globals (__thiscall, 0 args):
 * - CFreeLookCameraMode: int* m_pModeId at +0x28; CCameraOwner* m_pOwner at +0x38 (vtable +0x8C SetCameraLock(int, int)); float m_fPitch at +0x40; float m_fYaw at +0x44; int m_bActive at +0x50.
 * - Globals: g_pAppManager (CAppManager* with inline GetClientApp() returning m_pClientApp at +0xA0 -> GetPlayerObject()); g_nCameraLockTag (int camera lock tag); g_vDefaultForward (GameVec3 default reference axis (0, 0, 1)).
 * - CPlayerObject: vtable +0x74 GetFacingController() returning CFacingController* (SetDesiredFacing(const GameVec3*)); member SetFacing(GameVec3 vDir, int bImmediate, int nMode, float fTurnSpeed).
 * 
 * Algorithm & Side Effects:
 * 1. Queries g_pAppManager->GetClientApp()->GetPlayerObject() (discarded) and releases the camera lock via m_pOwner->SetCameraLock(g_nCameraLockTag, 0).
 * 2. Reads nMode = *m_pModeId:
 *    - If nMode == 0x106E (forward-align mode): builds qRot = EulerAnglesToQuat(m_fYaw, m_fPitch, 0.0f), rotates g_vDefaultForward into vDir, snaps player facing via SetFacing(vDir, 1, 0, 360.0f), and updates GetFacingController()->SetDesiredFacing(&vDir) when non-null.
 *    - Else if nMode == 0x1073 (reverse-align mode): performs the same sequence using -g_vDefaultForward.
 * 3. Clears m_bActive = 0 before returning.
 * 
 * Compiler Codegen Details (MSVC 7.1 /O2):
 * - Exact 0x3c-byte stack frame with ebx/esi/edi saved.
 * - Giving GameQuat an empty default constructor enables return-value copy elision on EulerAnglesToQuat (eliminating 16 redundant dword-copy instructions), and accessing m_pClientApp through inline CAppManager::GetClientApp() aligns both the SetFacing argument-push schedule and the shared SetDesiredFacing tail across all 283 instructions (982 bytes).
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    GameVec3 operator-() const {
        return GameVec3(-x, -y, -z);
    }
};

struct GameQuat {
    float w;
    float x;
    float y;
    float z;
    GameQuat() {}
};

extern "C" GameQuat __cdecl EulerAnglesToQuat(float fYaw, float fPitch, float fRoll);

__forceinline GameVec3 RotateByQuat(const GameQuat& q, const GameVec3& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float fXX = q.x * q.x;
    float fYY = q.y * q.y;
    float fZZ = q.z * q.z;
    float fXY = q.y * q.x;
    float fXZ = q.z * q.x;
    float fWX = q.x * q.w;
    float fYZ = q.z * q.y;
    float fWY = q.y * q.w;
    float fWZ = q.z * q.w;

    return GameVec3(
        v.x + 2.0f * (-(fYY + fZZ) * v.x + (fXY - fWZ) * v.y + (fWY + fXZ) * v.z),
        v.y + 2.0f * ((fYZ - fWX) * v.z - (fXX + fZZ) * v.y + (fXY + fWZ) * v.x),
        v.z + 2.0f * ((fYZ + fWX) * v.y - (fXX + fYY) * v.z + (fXZ - fWY) * v.x)
    );
}

class CFacingController {
public:
    void SetDesiredFacing(const GameVec3* pDir);
};

class CPlayerObject {
public:
    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0c() = 0;
    virtual void V10() = 0; virtual void V14() = 0; virtual void V18() = 0; virtual void V1c() = 0;
    virtual void V20() = 0; virtual void V24() = 0; virtual void V28() = 0; virtual void V2c() = 0;
    virtual void V30() = 0; virtual void V34() = 0; virtual void V38() = 0; virtual void V3c() = 0;
    virtual void V40() = 0; virtual void V44() = 0; virtual void V48() = 0; virtual void V4c() = 0;
    virtual void V50() = 0; virtual void V54() = 0; virtual void V58() = 0; virtual void V5c() = 0;
    virtual void V60() = 0; virtual void V64() = 0; virtual void V68() = 0; virtual void V6c() = 0;
    virtual void V70() = 0;
    virtual CFacingController* GetFacingController() = 0;

    void SetFacing(GameVec3 vDir, int bImmediate, int nMode, float fTurnSpeed);
};

class CClientApp {
public:
    CPlayerObject* GetPlayerObject();
};

struct CAppManager {
    unsigned int m_pad00[40];
    CClientApp* m_pClientApp;
    CClientApp* GetClientApp() const { return m_pClientApp; }
};

class CCameraOwner {
public:
    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0c() = 0;
    virtual void V10() = 0; virtual void V14() = 0; virtual void V18() = 0; virtual void V1c() = 0;
    virtual void V20() = 0; virtual void V24() = 0; virtual void V28() = 0; virtual void V2c() = 0;
    virtual void V30() = 0; virtual void V34() = 0; virtual void V38() = 0; virtual void V3c() = 0;
    virtual void V40() = 0; virtual void V44() = 0; virtual void V48() = 0; virtual void V4c() = 0;
    virtual void V50() = 0; virtual void V54() = 0; virtual void V58() = 0; virtual void V5c() = 0;
    virtual void V60() = 0; virtual void V64() = 0; virtual void V68() = 0; virtual void V6c() = 0;
    virtual void V70() = 0; virtual void V74() = 0; virtual void V78() = 0; virtual void V7c() = 0;
    virtual void V80() = 0; virtual void V84() = 0; virtual void V88() = 0;
    virtual void SetCameraLock(int nCameraTag, int bLock) = 0;
};

extern CAppManager* g_pAppManager;
extern int g_nCameraLockTag;
extern GameVec3 g_vDefaultForward;

class CFreeLookCameraMode {
public:
    unsigned int m_pad00[10];
    int* m_pModeId;
    unsigned int m_pad2c[3];
    CCameraOwner* m_pOwner;
    unsigned int m_pad3c;
    float m_fPitch;
    float m_fYaw;
    unsigned int m_pad48[2];
    int m_bActive;

    void OnExitMode();
};

void CFreeLookCameraMode::OnExitMode() {
    g_pAppManager->GetClientApp()->GetPlayerObject();
    m_pOwner->SetCameraLock(g_nCameraLockTag, 0);

    int nMode = *m_pModeId;
    if (nMode == 0x106e) {
        GameQuat qRot = EulerAnglesToQuat(m_fYaw, m_fPitch, 0.0f);
        GameVec3 vDir = RotateByQuat(qRot, g_vDefaultForward);
        g_pAppManager->GetClientApp()->GetPlayerObject()->SetFacing(vDir, 1, 0, 360.0f);
        CPlayerObject* pPlayer = g_pAppManager->GetClientApp()->GetPlayerObject();
        if (pPlayer->GetFacingController() != NULL) {
            pPlayer->GetFacingController()->SetDesiredFacing(&vDir);
        }
    } else if (nMode == 0x1073) {
        GameQuat qRot = EulerAnglesToQuat(m_fYaw, m_fPitch, 0.0f);
        GameVec3 vDir = RotateByQuat(qRot, -g_vDefaultForward);
        g_pAppManager->GetClientApp()->GetPlayerObject()->SetFacing(vDir, 1, 0, 360.0f);
        CPlayerObject* pPlayer = g_pAppManager->GetClientApp()->GetPlayerObject();
        if (pPlayer->GetFacingController() != NULL) {
            pPlayer->GetFacingController()->SetDesiredFacing(&vDir);
        }
    }

    m_bActive = 0;
}
