// Function: je_render_00631670
// Address:  0x00631670 (802 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T19:38:20.085Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00631670
/*
 * Notes:
 * PartEmitter::GetParticleAxes builds the right and up axes of a particle billboard. Render type 5 takes both axes straight from the particle's own quaternion. Render type 4 aligns up with the velocity and takes right as normalize(cross(up, camera normal)), falling back to the global unit X vector when that is zero (velocity parallel to the view). Every other type starts from the X axis of the camera quaternion, or of the particle quaternion when the particle's flag at +0x68 and emitter node flag bit 9 are both set, and rotates it by the particle angle (+0x20) around the camera or particle normal with an axis-angle (Rodrigues) matrix. Up is then cross(normal, right). The normal must be unit length, otherwise the billboard is scaled as well as rotated. The angle is in radians. Field and helper names are inferred.
 */

#include <math.h>

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    int IsZero() const;
};

struct Quaternion {
    float w;
    float x;
    float y;
    float z;

    Vector GetAxisX() const {
        return Vector(
            1.0f - 2.0f * (y * y + z * z),
            2.0f * (y * x + z * w),
            2.0f * (z * x - y * w)
        );
    }

    __forceinline void GetAxisXOut(float& rx, float& ry, float& rz) const {
        rx = 1.0f - 2.0f * (y * y + z * z);
        ry = 2.0f * (y * x + z * w);
        rz = 2.0f * (z * x - y * w);
    }

    Vector GetAxisZ() const {
        return Vector(
            2.0f * (w * y + x * z),
            2.0f * (z * y - x * w),
            1.0f - 2.0f * (y * y + x * x)
        );
    }
};

struct Particle {
    unsigned char m_pad00[0x20];
    float m_fAngle;
    unsigned char m_pad24[0x10];
    Quaternion m_qOri;
    Vector m_vNormal;
    unsigned char m_pad50[0x18];
    unsigned char m_bUseParticleOri;
};

struct MdlNodeEmitter {
    unsigned char m_pad00[0x1e4];
    unsigned int m_dwFlags;

    bool GetFlag9() const { return (m_dwFlags >> 9) & 1; }
};

extern Vector g_vUnitX;

extern "C" {
    Vector __cdecl VectorCross(const Vector& a, const Vector& b);
    Vector __cdecl VectorNormalize(const Vector& v);
}

// Diagonal term of an axis-angle rotation matrix: 1 + (n^2 - 1)(1 - cos).
inline float RotationDiagonal(const float& fAxis, const float& fOneMinusCos) {
    return (fAxis * fAxis - 1.0f) * fOneMinusCos + 1.0f;
}

struct PartEmitter {
    unsigned char m_pad00[0x4];
    MdlNodeEmitter* m_pEmitterNode;
    unsigned char m_pad08[0x128];
    int m_nRenderType;

    void GetParticleAxes(
        Vector& vOutRight,
        Vector& vOutUp,
        const Particle* pParticle,
        const Vector& vVelocity,
        const Vector& vCameraNormal,
        const Quaternion& qCameraOri
    );
};

void PartEmitter::GetParticleAxes(
    Vector& vOutRight,
    Vector& vOutUp,
    const Particle* pParticle,
    const Vector& vVelocity,
    const Vector& vCameraNormal,
    const Quaternion& qCameraOri
) {
    if (m_nRenderType == 5) {
        vOutRight = pParticle->m_qOri.GetAxisX();
        vOutUp = pParticle->m_qOri.GetAxisZ();
        return;
    }

    if (m_nRenderType == 4) {
        vOutUp = vVelocity;
        vOutRight = VectorNormalize(VectorCross(vOutUp, vCameraNormal));
        if (vOutRight.IsZero()) {
            vOutRight = g_vUnitX;
        }
        return;
    }

    float fRx, fRy, fRz;
    const Vector* pAxis;
    if (pParticle->m_bUseParticleOri && m_pEmitterNode->GetFlag9()) {
        pParticle->m_qOri.GetAxisXOut(fRx, fRy, fRz);
        pAxis = &pParticle->m_vNormal;
    } else {
        qCameraOri.GetAxisXOut(fRx, fRy, fRz);
        pAxis = &vCameraNormal;
    }

    float fSin = sinf(pParticle->m_fAngle);
    float fOneMinusCos = 1.0f - cosf(pParticle->m_fAngle);

    float xy = pAxis->x * pAxis->y * fOneMinusCos;
    float xz = pAxis->x * pAxis->z * fOneMinusCos;
    float yz = pAxis->y * pAxis->z * fOneMinusCos;
    float sx = fSin * pAxis->x;
    float sy = fSin * pAxis->y;
    float sz = fSin * pAxis->z;

    vOutRight.x = RotationDiagonal(pAxis->x, fOneMinusCos) * fRx + (xy - sz) * fRy + (sy + xz) * fRz;
    vOutRight.y = (RotationDiagonal(pAxis->y, fOneMinusCos) * fRy + (yz - sx) * fRz) + (xy + sz) * fRx;
    vOutRight.z = RotationDiagonal(pAxis->z, fOneMinusCos) * fRz + (xz - sy) * fRx + (sx + yz) * fRy;

    vOutUp.x = vOutRight.z * pAxis->y - vOutRight.y * pAxis->z;
    vOutUp.y = vOutRight.x * pAxis->z - vOutRight.z * pAxis->x;
    vOutUp.z = vOutRight.y * pAxis->x - vOutRight.x * pAxis->y;
}
