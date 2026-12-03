// Function: je_game_0041fa50
// Address:  0x0041fa50 (1043 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:21:27.024Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041fa50
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall free-camera update method (VA 0x0041FA50, 1043 bytes, 287 instructions, 5 float stack arguments: moveForward, moveStrafe, lookYaw, lookPitch, deltaTime; ret 0x14, local frame 0xA4). Struct layout on FreeCamController (`this` in ECX/ESI): +0x38 enabled flag (uint32_t), +0x3C CameraObject* pointer, +0x40 m_fPitch (degrees), +0x44 m_fYaw (degrees), +0x48 m_nVerticalMode flag (uint32_t). Early-returns if +0x38 or +0x3C is zero. When keyboard key 0x2C (via [g_pAppSystem+0xB4]) is not pressed, updates the cursor helper and re-centers the Windows cursor via USER32!SetCursorPos(width >> 1, height >> 1) when focus and window-active ([g_pEngineWindow+0x5CC]) flags are non-zero. Reads the camera orientation quaternion (vtable +0xB0) and extracts its basis axes; when |axisX.z| > 0.7f (near-vertical gimbal lock), reconstructs a horizontal reference axis from Cross(axisY, +/-g_vUnitZ) based on the sign of axisZ.z, otherwise projects axisX onto the XY plane and normalizes. Recomputes m_fPitch = atan2(axisY.z, Dot(axisY, Cross(g_vUnitZ, axisX))) * 57.29578f and m_fYaw = atan2(axisX.y, axisX.x) * 57.29578f, fetches camera position (vtable +0xAC), and builds a flat forward vector (-sin(DegToRad(yaw)), cos(DegToRad(yaw)), 0). Moves forward by 15.0f * dt either along -Z (when m_nVerticalMode != 0) or transformed through the 36-byte 3x3 rotation matrix returned by Quat::ToMatrix3() (which accounts for the 0x24-byte slot at esp+0x88 making the total frame 0xA4 bytes), applies lateral strafe via Cross(flatForward, (0, 0, moveStrafe * dt * 15.0f)), adjusts Z by -/+0.5f on key buffer bytes +0x2E / +0x30, and commits position (vtable +0x9C). Finally applies 360.0f * dt pitch/yaw deltas, clamps m_fPitch to [0.0f, 120.0f], builds a quaternion via QuatFromEuler(yaw, pitch, 0.0f), and commits orientation (vtable +0xA0). Defining Quat with constructors and operator= (while keeping default trivial copy semantics) and passing Vec3* out-param inside GetUpZ matches MSVC 2003 x87 instruction scheduling, esp+0x1C read at L52, and ecx-based 16-byte stack-copy with [esi+0x3C] reload at L272-L282.
 */

#include "je_common.h"
#include <math.h>

extern "C" __declspec(dllimport) int __stdcall SetCursorPos(int X, int Y);

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    Vec3 operator-() const {
        return Vec3(-x, -y, -z);
    }
    Vec3& operator+=(const Vec3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

struct Matrix3 {
    float m[3][3];
};

struct Quat {
    float x, y, z, w;
    Quat() {}
    Quat(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
    Quat& operator=(const Quat& o) { x=o.x; y=o.y; z=o.z; w=o.w; return *this; }
    Vec3 GetAxisX();
    Vec3 GetAxisY();
    void GetAxisZ(Vec3* out);
    Matrix3 ToMatrix3();
};

extern Vec3 CrossProduct(const Vec3& a, const Vec3& b);
extern Vec3 NormalizeVector(const Vec3& v);
extern float DegToRad(float deg);
extern Vec3 TransformVector(const Matrix3& m, const Vec3& v);
extern Quat QuatFromEuler(float yaw, float pitch, float roll);

extern const Vec3 g_vUnitZ;

struct InputDevice {
    int32_t CheckKey(int32_t key);
};

struct AppSystem {
    uint8_t pad00[0xb4];
    InputDevice* m_pInput;
};

struct CursorHelper {
    uint32_t m_nDummy;
    void Update();
};

struct EngineWindow {
    uint8_t pad00[0x5cc];
    uint32_t m_nActive;
};

struct KeyBuffer {
    uint8_t m_aKeys[0x100];
};

extern AppSystem* g_pAppSystem;
extern CursorHelper g_CursorHelper;
extern uint32_t g_nHasFocus;
extern EngineWindow* g_pEngineWindow;
extern uint32_t g_nScreenWidth;
extern uint32_t g_nScreenHeight;
extern KeyBuffer* g_pKeyBuffer;

struct CameraObject {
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
    virtual Vec3 SetPosition(Vec3 pos);
    virtual Quat SetOrientation(Quat q);
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual Vec3 GetPosition();
    virtual Quat GetOrientation();
};

struct FreeCamController {
    uint8_t pad00[0x38];
    uint32_t m_nEnabled;
    CameraObject* m_pCamera;
    float m_fPitch;
    float m_fYaw;
    uint32_t m_nVerticalMode;

    void sub_0041fa50(float moveForward, float moveStrafe, float lookYaw, float lookPitch, float deltaTime);
};

inline float ClampFloat(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

inline float GetUpZ(Quat& q) { Vec3 v; q.GetAxisZ(&v); return v.z; }

inline float DotProduct(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

void FreeCamController::sub_0041fa50(float moveForward, float moveStrafe, float lookYaw, float lookPitch, float deltaTime) {
    if (m_nEnabled == 0 || m_pCamera == 0) {
        return;
    }

    if (g_pAppSystem->m_pInput->CheckKey(0x2c) == 0) {
        g_CursorHelper.Update();
        if (g_nHasFocus != 0 && g_pEngineWindow->m_nActive != 0) {
            SetCursorPos(g_nScreenWidth >> 1, g_nScreenHeight >> 1);
        }
    }

    Quat q = m_pCamera->GetOrientation();
    Vec3 axisX = q.GetAxisX();
    Vec3 axisY = q.GetAxisY();

    if (fabs(axisX.z) > 0.7f) {
        if (GetUpZ(q) >= 0.0f) {
            axisX = NormalizeVector(CrossProduct(axisY, g_vUnitZ));
        } else {
            axisX = NormalizeVector(CrossProduct(axisY, -g_vUnitZ));
        }
    } else {
        axisX = NormalizeVector(Vec3(axisX.x, axisX.y, 0.0f));
    }

    Vec3 horiz = CrossProduct(g_vUnitZ, axisX);
    m_fPitch = (float)(atan2(axisY.z, DotProduct(axisY, horiz)) * 57.29578f);
    m_fYaw = (float)(atan2(axisX.y, axisX.x) * 57.29578f);

    Vec3 pos = m_pCamera->GetPosition();
    Vec3 flatForward((float)-sin(DegToRad(m_fYaw)), (float)cos(DegToRad(m_fYaw)), 0.0f);

    if (m_nVerticalMode != 0) {
        pos.z -= moveForward * deltaTime * 15.0f;
    } else {
        pos += TransformVector(q.ToMatrix3(), Vec3(0.0f, 0.0f, moveForward * deltaTime * 15.0f));
    }

    pos += CrossProduct(flatForward, Vec3(0.0f, 0.0f, moveStrafe * deltaTime * 15.0f));

    if (g_pKeyBuffer->m_aKeys[0x2e] != 0) {
        pos.z -= 0.5f;
    } else if (g_pKeyBuffer->m_aKeys[0x30] != 0) {
        pos.z += 0.5f;
    }

    m_pCamera->SetPosition(pos);

    m_fPitch -= lookPitch * deltaTime * 360.0f;
    m_fYaw -= lookYaw * deltaTime * 360.0f;

    m_fPitch = ClampFloat(m_fPitch, 0.0f, 120.0f);

    m_pCamera->SetOrientation(QuatFromEuler(m_fYaw, m_fPitch, 0.0f));
}
