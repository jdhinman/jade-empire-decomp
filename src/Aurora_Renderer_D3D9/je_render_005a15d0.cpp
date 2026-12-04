// Function: je_render_005a15d0
// Address:  0x005a15d0 (571 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T20:17:26.109Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a15d0
/*
 * Notes:
 * Orients an Aurora scene look-at object toward a target node while preserving its original roll angle (AuroraLookAtObject::LookAtTarget, __thiscall, 1 stack arg, ret 0x4). Computes the world-space vector from this object's position at +0x78 to the target node's position at +0x7c, then transforms that direction into the parent hierarchy's local space using the transform matrix at +0x40 on the verified transform node (holder at +0x24c, node type flags bitmask 0x1001) via TransformVector (0x005c0bd0). Saves the current roll from m_qOrientation (+0x84, w/x/y/z) via GetQuatRoll (0x005c5130), zeroes roll by rebuilding the quaternion from GetQuatPitch (0x005c13b0) and GetQuatYaw (0x005c1370) through QuatFromEuler (0x005c4cc0), extracts the local Y-forward axis from the zero-roll quaternion, computes the shortest-arc delta rotation to localDir via QuatBetweenVectors (0x005c14d0), composes delta * m_qOrientation, and finally reapplies the saved roll with QuatFromEuler. Useful for camera/head-tracking mods adjusting look-at targets or roll-lock behavior.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

struct AuroraQuat {
    float w, x, y, z;
    AuroraQuat() {}
    AuroraQuat(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}

    __forceinline Vec3 GetForward() const {
        const AuroraQuat& q = *this;
        Vec3 v;
        v.x = (q.x * q.y - q.w * q.z) * 2.0f;
        v.y = 1.0f - (q.z * q.z + q.x * q.x) * 2.0f;
        v.z = (q.z * q.y + q.w * q.x) * 2.0f;
        return v;
    }

    __forceinline AuroraQuat operator*(const AuroraQuat& rhs) const {
        return AuroraQuat(
            w * rhs.w - x * rhs.x - y * rhs.y - z * rhs.z,
            w * rhs.x + y * rhs.z + x * rhs.w - z * rhs.y,
            w * rhs.y - x * rhs.z + y * rhs.w + z * rhs.x,
            w * rhs.z + x * rhs.y - y * rhs.x + z * rhs.w
        );
    }
};

struct AuroraTransform {
    uint8_t m_data[64];
};

struct AuroraBaseNode {
    uint32_t m_nTypeFlags;
    uint8_t m_pad04[0x3c];
    AuroraTransform m_xform;

    AuroraBaseNode* AsTransformNode() {
        return ((m_nTypeFlags & 0x1001) == 0x1001) ? this : 0;
    }
};

struct AuroraNodeHolder {
    uint32_t m_pad00;
    AuroraBaseNode* m_pNode;
};

struct AuroraTargetNode {
    uint8_t m_pad00[0x7c];
    Vec3 m_vPos;
};

extern void __cdecl TransformVector(Vec3* out, const Vec3* in, const AuroraTransform* xform);
extern float __cdecl GetQuatRoll(AuroraQuat q);
extern float __cdecl GetQuatPitch(const AuroraQuat* q);
extern float __cdecl GetQuatYaw(const AuroraQuat* q);
extern AuroraQuat __cdecl QuatFromEuler(float pitch, float yaw, float roll);
extern void __cdecl QuatBetweenVectors(AuroraQuat* out, Vec3 from, Vec3 to);

struct AuroraLookAtObject {
    uint8_t m_pad00[0x78];
    Vec3 m_vPos;
    AuroraQuat m_qOrientation;
    uint8_t m_pad94[0x24c - 0x94];
    AuroraNodeHolder* m_pHolder;

    void LookAtTarget(AuroraTargetNode* pTarget);
};

void AuroraLookAtObject::LookAtTarget(AuroraTargetNode* pTarget) {
    AuroraQuat delta;
    Vec3 localDir;
    {
        AuroraBaseNode* pNode = m_pHolder->m_pNode->AsTransformNode();
        Vec3 diff;
        diff.x = pTarget->m_vPos.x - m_vPos.x;
        diff.y = pTarget->m_vPos.y - m_vPos.y;
        diff.z = pTarget->m_vPos.z - m_vPos.z;
        TransformVector(&localDir, &diff, &pNode->m_xform);
    }
    float savedRoll = GetQuatRoll(m_qOrientation);
    m_qOrientation = QuatFromEuler(GetQuatPitch(&m_qOrientation), GetQuatYaw(&m_qOrientation), 0.0f);
    QuatBetweenVectors(&delta, m_qOrientation.GetForward(), localDir);
    m_qOrientation = delta * m_qOrientation;
    m_qOrientation = QuatFromEuler(GetQuatPitch(&m_qOrientation), GetQuatYaw(&m_qOrientation), savedRoll);
}
