// Function: je_render_00631400
// Address:  0x00631400 (618 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:18.008Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00631400
/*
 * Notes:
 * Purpose: AuroraRendererD3D9::sub_00631400 resolves the active camera/billboard basis axis (*pOutAxis), orientation quaternion (*pOutQuat), and optional aligned direction vector (*pOutDir) according to the renderer's mode flag at offset 0x130 (m_nCameraMode). Struct layout and offsets: AuroraRendererD3D9 stores m_nCameraMode (int32_t) at +0x130 and a cached orientation quaternion (Quat: float w, x, y, z) at +0x19C; global CameraState* g_pCameraState holds its orientation Quat at +0x88 (+0x88=w, +0x8C=x, +0x90=y, +0x94=z). Mode behavior: mode 0 computes the Z-axis of g_pCameraState->orientation via Quat::GetZAxis() = (2*(wy+xz), 2*(zy-xw), 1-2*(y^2+x^2)) and copies that quaternion; mode 2 writes the global default axis and identity quaternion Quat(1,0,0,0); mode 1 extracts an axis from m_qOrientation via je_game_00412380 (Quat::GetAxisA) and copies m_qOrientation; mode 4 extracts GetAxisA from g_pCameraState->orientation, copies the quaternion, and sets *pOutDir to g_vLightDir or -g_vLightDir depending on whether Dot(g_vLightDir, pOutQuat->GetAxisB()) (via je_game_00412330) is >= 0.0f. ABI & codegen notes: __thiscall member with 3 pointer stack arguments (ret 0xC) and 0x10-byte local frame for Vec3/Quat temporaries. Defining Quat::GetZAxis() as an inline const method returning Vec3(...) is essential for MSVC 7.1 (/O2 /Ob2 /Oy) to emit exact fld/fmul operand ordering and x87 CSE of x and y. Edge cases: any m_nCameraMode value outside {0, 1, 2, 4} leaves all three output pointers untouched; pOutDir is only written in mode 4, and g_pCameraState must be non-null for modes 0 and 4.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
};

inline float Dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + (a.z * b.z + a.y * b.y);
}

struct Quat {
    float w, x, y, z;
    Quat() {}
    Quat(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}
    Vec3 GetZAxis() const {
        return Vec3(
            (w * y + x * z) * 2.0f,
            (z * y - x * w) * 2.0f,
            1.0f - (y * y + x * x) * 2.0f
        );
    }
    Vec3 GetAxisA() const;
    Vec3 GetAxisB() const;
};

struct CameraState {
    uint8_t pad_00[0x88];
    Quat orientation;
};

extern CameraState* g_pCameraState;
extern Vec3 g_vDefaultAxis;
extern Vec3 g_vLightDir;

class AuroraRendererD3D9 {
public:
    uint8_t pad_000[0x130];
    int32_t m_nCameraMode;
    uint8_t pad_134[0x68];
    Quat m_qOrientation;

    void sub_00631400(Vec3* pOutAxis, Quat* pOutQuat, Vec3* pOutDir);
};

void AuroraRendererD3D9::sub_00631400(Vec3* pOutAxis, Quat* pOutQuat, Vec3* pOutDir) {
    if (m_nCameraMode == 0) {
        *pOutAxis = g_pCameraState->orientation.GetZAxis();
        *pOutQuat = g_pCameraState->orientation;
    } else if (m_nCameraMode == 2) {
        *pOutAxis = g_vDefaultAxis;
        *pOutQuat = Quat(1.0f, 0.0f, 0.0f, 0.0f);
    } else if (m_nCameraMode == 1) {
        *pOutAxis = m_qOrientation.GetAxisA();
        *pOutQuat = m_qOrientation;
    } else if (m_nCameraMode == 4) {
        *pOutAxis = g_pCameraState->orientation.GetAxisA();
        *pOutQuat = g_pCameraState->orientation;
        if (Dot(g_vLightDir, pOutQuat->GetAxisB()) >= 0.0f) {
            *pOutDir = g_vLightDir;
        } else {
            *pOutDir = -g_vLightDir;
        }
    }
}
