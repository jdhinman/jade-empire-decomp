// Function: je_ai_0044b9e0
// Address:  0x0044b9e0 (1372 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:40:28.051Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0044b9e0
/*
 * Notes:
 * Subsystem & Role: Combat / Player Movement Controller (`CCombatStyles::ExecuteMovement`, VA 0x0044b9e0, 1372 bytes). Processes directional stick/movement input (`moveX`, `moveY`) for a `CPlayerCreature`, routing either through combat-style movement actions when the combat state machine is active (`*m_pStateHolder->m_pState == 0x10`) or falling back to direct locomotion via the player mover interface.
 * 
 * ABI & Register Mapping: `__thiscall` (`this` = `CCombatStyles*` in `ecx`, preserved in `edi`; stack arguments `float moveX`, `float moveY`, `CPlayerCreature* pCreature`, callee-cleaned `ret 0xc`; 0x40-byte local stack frame; x87 FPU arithmetic).
 * 
 * Struct Layouts & Offsets: `CCombatStyles` holds `m_nMoveFlag` at `+0x04` and `m_pStateHolder` at `+0x48` (dereferenced at `+0x08` to a `uint32_t*` state flag). `CGameApp` (`g_pApp`) provides `m_pWorld` at `+0xa0`, `m_pRules` at `+0xac` (`m_pStyleTable` at `+0x0c`, style array at `+0x4c` with 0xbc-byte `CCombatStyleEntry` elements having `m_bAllowsCombatMove` at `+0x84`), and `m_nControlMode` at `+0x7c0`. `CGameWorld` stores `m_pCameraMgr` at `+0x124` (vtable `+0x2c` `GetForward()` returning 16-byte `Vector4`, vtable `+0x90` `GetCamera(int32_t)` whose `CCameraObject` vtable `+0x10` is `GetType()`). `CPlayerCreature` exposes virtual `GetCombatStyle()` at vtable `+0x11c`, orientation block at `+0x50`, `m_pAnimComp` at `+0x358`, `m_targetComp` at `+0x58c`, and `m_pMover` at `+0x7ec` (`CMoverInterface` vtable `+0x08` `GetInfo()`, `+0x0c` `SetMoveY(float)`, `+0x10` `SetMoveX(float)`).
 * 
 * Behavior & Edge Cases: Defaults `pCreature` to `g_pApp->m_pWorld->GetPlayerCreature()` when null. Combat style `0x4c` permits movement unless `GetAnimState()` is in special states `0xc2..0xc4`; otherwise the style table flag at `+0x84` governs combat movement. Under control modes 1 or 2 with stick magnitude >= 0.1 on either axis, camera type `0x1070` and area mode `0x51` select camera-relative movement: when untargeted (`GetTargetId() == g_nInvalidObjectId`), builds a yaw-delta Euler quaternion (`camYaw - GetOrientationYaw`) and rotates either `(moveY, 0, 0)` or `(0, -moveX, 0)` depending on dominant axis, normalizes, and calls `CPlayerCreature::Move`; when targeted, optionally inverts inputs if `GetInfo()->m_bInvertControls` (`+0x18`) is non-zero. Successful combat moves zero the mover axes. Outside combat movement, active animation components without states 8 or 9 pass `(-moveY, moveX)` directly to the mover.
 * 
 * MSVC .NET 2003 Codegen Rationale: Returning 16-byte `Vector4` from `CCameraManager::GetForward()` sets the exact `sub esp, 0x40` frame; wrapping `CTargetComponent::GetTarget` in an inline `GetTargetId()` reproduces stack slot reuse at `[esp+0x54]`. The two inlined quaternion rotations (`RotateForward` and `RotateLateral`) preserve the exact `w == 1.0f || w == -1.0f` identity fast paths, four x87 stack spills, and the two distinct `c2.dll` x87 term-ordering schedules (`(A-D)+B` vs `(B-D)+A`) observed across the two branches.
 */

#include "je_common.h"
#include <math.h>

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    void Normalize();
};

struct CQuaternion {
    float w, x, y, z;
    CVector RotateForward(const CVector &v) const;
    CVector RotateLateral(const CVector &v) const;
};

struct CMoverInfo {
    uint8_t pad00[0x18];
    int32_t m_bInvertControls;
};

struct CMoverInterface {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual CMoverInfo *GetInfo();
    virtual void SetMoveY(float val);
    virtual void SetMoveX(float val);
};

struct CAnimComponent {
    int32_t IsActive();
};

struct CTargetComponent {
    void GetTarget(uint32_t *outId);
    uint32_t GetTargetId() { uint32_t id; GetTarget(&id); return id; }
};

struct CPlayerCreature {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58(); virtual void vfn_5c();
    virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78(); virtual void vfn_7c();
    virtual void vfn_80(); virtual void vfn_84(); virtual void vfn_88(); virtual void vfn_8c();
    virtual void vfn_90(); virtual void vfn_94(); virtual void vfn_98(); virtual void vfn_9c();
    virtual void vfn_a0(); virtual void vfn_a4(); virtual void vfn_a8(); virtual void vfn_ac();
    virtual void vfn_b0(); virtual void vfn_b4(); virtual void vfn_b8(); virtual void vfn_bc();
    virtual void vfn_c0(); virtual void vfn_c4(); virtual void vfn_c8(); virtual void vfn_cc();
    virtual void vfn_d0(); virtual void vfn_d4(); virtual void vfn_d8(); virtual void vfn_dc();
    virtual void vfn_e0(); virtual void vfn_e4(); virtual void vfn_e8(); virtual void vfn_ec();
    virtual void vfn_f0(); virtual void vfn_f4(); virtual void vfn_f8(); virtual void vfn_fc();
    virtual void vfn_100(); virtual void vfn_104(); virtual void vfn_108(); virtual void vfn_10c();
    virtual void vfn_110(); virtual void vfn_114(); virtual void vfn_118();
    virtual int32_t GetCombatStyle();

    uint8_t pad04[0x4c];
    uint8_t m_orientation[0x308];
    CAnimComponent *m_pAnimComp;
    uint8_t pad35c[0x230];
    CTargetComponent m_targetComp;
    uint8_t pad58d[0x25f];
    CMoverInterface *m_pMover;

    CMoverInterface *GetMover() { return m_pMover; }
    int32_t GetAnimState();
    int32_t Move(float x, float y, uint32_t flag);
    int32_t HasState(int32_t state);
};

struct CCameraObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual int32_t GetType();
};

struct CCameraManager {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28();
    virtual Vector4 GetForward();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58(); virtual void vfn_5c();
    virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78(); virtual void vfn_7c();
    virtual void vfn_80(); virtual void vfn_84(); virtual void vfn_88(); virtual void vfn_8c();
    virtual CCameraObject *GetCamera(int32_t idx);
};

struct CGameWorld {
    uint8_t pad00[0x124];
    CCameraManager *m_pCameraMgr;

    CPlayerCreature *GetPlayerCreature();
    int32_t GetAreaMode();
};

struct CCombatStyleEntry {
    uint8_t pad00[0x84];
    int32_t m_bAllowsCombatMove;
    uint8_t pad88[0x34];
};

struct CCombatStyleArray {
    CCombatStyleEntry *m_pData;
    CCombatStyleEntry &operator[](int32_t idx) { return m_pData[idx]; }
};

struct CCombatStyleTable {
    uint8_t pad00[0x4c];
    CCombatStyleArray m_arrStyles;
};

struct CGameRules {
    uint8_t pad00[0x0c];
    CCombatStyleTable *m_pStyleTable;
};

struct CGameApp {
    uint8_t pad00[0xa0];
    CGameWorld *m_pWorld;
    uint8_t padA4[0x08];
    CGameRules *m_pRules;
    uint8_t padB0[0x710];
    int32_t m_nControlMode;
};

struct CCombatStateHolder {
    uint8_t pad00[0x08];
    uint32_t *m_pState;
};

struct CCombatStyles {
    uint32_t m_nPad00;
    uint32_t m_nMoveFlag;
    uint8_t pad08[0x40];
    CCombatStateHolder *m_pStateHolder;

    void ExecuteMovement(float moveX, float moveY, CPlayerCreature *pCreature);
};

extern CGameApp *g_pApp;
extern uint32_t g_nInvalidObjectId;

extern "C" {
    float GetYaw(const Vector4 *v);
    float GetOrientationYaw(const void *orient);
    void MakeEulerQuat(CQuaternion *out, float z, float y, float x);
}

__forceinline CVector CQuaternion::RotateForward(const CVector &v) const {
    if (w == 1.0f || w == -1.0f) {
        return v;
    }
    float xx = x * x;
    float yy = y * y;
    float zz = z * z;
    float xy = x * y;
    float xz = x * z;
    float wx = w * x;
    float yz = y * z;
    float wy = w * y;
    float wz = w * z;
    CVector out;
    out.x = v.x + 2.0f * ((xy - wz) * v.y - (zz + yy) * v.x + (wy + xz) * v.z);
    out.y = v.y + 2.0f * ((wz + xy) * v.x - (zz + xx) * v.y + (yz - wx) * v.z);
    out.z = v.z + 2.0f * ((xz - wy) * v.x - (yy + xx) * v.z + (yz + wx) * v.y);
    return out;
}

__forceinline CVector CQuaternion::RotateLateral(const CVector &v) const {
    if (w == 1.0f || w == -1.0f) {
        return v;
    }
    float xx = x * x;
    float yy = y * y;
    float zz = z * z;
    float xy = x * y;
    float xz = x * z;
    float wx = w * x;
    float yz = y * z;
    float wy = w * y;
    float wz = w * z;
    CVector out;
    out.x = v.x + 2.0f * ((xy - wz) * v.y - (zz + yy) * v.x + (wy + xz) * v.z);
    out.y = v.y + 2.0f * ((yz - wx) * v.z - (zz + xx) * v.y + (wz + xy) * v.x);
    out.z = v.z + 2.0f * ((yz + wx) * v.y - (yy + xx) * v.z + (xz - wy) * v.x);
    return out;
}

void CCombatStyles::ExecuteMovement(float moveX, float moveY, CPlayerCreature *pCreature) {
    if (!pCreature) {
        pCreature = g_pApp->m_pWorld->GetPlayerCreature();
    }
    int32_t animState = pCreature->GetAnimState();
    int32_t style = pCreature->GetCombatStyle();
    bool isSpecial = (style == 0x4c && (animState == 0xc2 || animState == 0xc3 || animState == 0xc4));
    CCombatStyleArray &styles = g_pApp->m_pRules->m_pStyleTable->m_arrStyles;
    int32_t canMove = (styles[pCreature->GetCombatStyle()].m_bAllowsCombatMove != 0)
                   || (style == 0x4c && !isSpecial);

    if (*m_pStateHolder->m_pState == 0x10 && canMove) {
        int32_t mode = g_pApp->m_nControlMode;
        if (mode == 1 || mode == 2) {
            float absX = (float)fabs(moveX);
            if (absX >= 0.1 || fabs(moveY) >= 0.1) {
                int32_t moved;
                if (g_pApp->m_pWorld->m_pCameraMgr->GetCamera(-1)->GetType() == 0x1070
                    && g_pApp->m_pWorld->GetAreaMode() == 0x51) {
                    if (pCreature->m_targetComp.GetTargetId() == g_nInvalidObjectId) {
                        float camYaw = GetYaw(&g_pApp->m_pWorld->m_pCameraMgr->GetForward());
                        CQuaternion q;
                        MakeEulerQuat(&q, camYaw - GetOrientationYaw(&pCreature->m_orientation), 0.0f, 0.0f);
                        CVector dir;
                        if (fabs(moveY) > absX) {
                            dir = q.RotateForward(CVector(moveY, 0.0f, 0.0f));
                        } else {
                            dir = q.RotateLateral(CVector(0.0f, -moveX, 0.0f));
                        }
                        dir.Normalize();
                        moved = pCreature->Move(dir.x, dir.y, m_nMoveFlag);
                    } else if (pCreature->m_pMover->GetInfo() && pCreature->m_pMover->GetInfo()->m_bInvertControls) {
                        moved = pCreature->Move(-moveX, -moveY, m_nMoveFlag);
                    } else {
                        moved = pCreature->Move(moveX, moveY, m_nMoveFlag);
                    }
                } else {
                    moved = pCreature->Move(moveX, moveY, m_nMoveFlag);
                }
                if (moved) {
                    g_pApp->m_pWorld->GetPlayerCreature()->GetMover()->SetMoveY(0.0f);
                    g_pApp->m_pWorld->GetPlayerCreature()->GetMover()->SetMoveX(0.0f);
                }
            }
        }
        return;
    }
    if (pCreature->m_pAnimComp->IsActive() && !pCreature->HasState(9) && !pCreature->HasState(8)) {
        g_pApp->m_pWorld->GetPlayerCreature()->GetMover()->SetMoveY(-moveY);
        g_pApp->m_pWorld->GetPlayerCreature()->GetMover()->SetMoveX(moveX);
    }
}
