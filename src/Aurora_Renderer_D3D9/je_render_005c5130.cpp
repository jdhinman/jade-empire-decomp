// Function: je_render_005c5130
// Address:  0x005c5130 (581 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:39:06.151Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c5130
/*
 * Notes:
 * Purpose: sub_005c5130 (Aurora_Renderer_D3D9.cpp, VA 0x005c5130, 581 bytes) extracts the roll (bank) Euler angle in degrees from a unit orientation quaternion passed by value. It sequentially removes the yaw and pitch rotations from a local copy of the quaternion before reading the remaining roll angle from the resulting rotation matrix:
 * 1. Computes yaw in radians from the quaternion rotation matrix elements m01 = 2*(x*y - z*w) and m11 = 1 - 2*(x*x + z*z) via atan2(-m01, m11), negates it (* -1.0f), constructs an axis-angle quaternion around g_axis1 (Z axis) via je_render_005c3010 (Quat::Quat(Vector3, float)), and left-multiplies q = Quat(g_axis1, -yaw) * q.
 * 2. Calls je_render_005c13b0(&q) (GetQuatPitch, defined earlier in Aurora_Renderer_D3D9.cpp at VA 0x005c13b0) to obtain pitch in degrees, converts to negative radians (* -0.017453292f = -pi/180), constructs Quat(g_axis2, -pitch_rad) via je_render_005c3010, and left-multiplies q again.
 * 3. Converts the de-yawed, de-pitched quaternion to a 3x3 rotation matrix (m00 = 1 - 2*(y*y + z*z), m20 = 2*(z*x - y*w)) and returns atan2(-m20, m00) * 57.29578f (180/pi) in degrees on x87 ST(0).
 * 
 * Struct Layout & Offsets: Aurora quaternion Quat stores scalar-first layout { float w (+0x00), x (+0x04), y (+0x08), z (+0x0c) } (16 bytes). Local frame is 0x20 bytes: [esp+0x00..0x0c] holds the inlined operator* product temporary r and [esp+0x10..0x1c] holds the axis-angle temporary constructed by Quat::Quat(Vector3, float). The by-value parameter q sits at [esp+0x24..0x30] (above the return address at [esp+0x20]) and is modified in place.
 * 
 * ABI & Codegen Rationale: sub_005c5130 uses __cdecl (caller cleans 16-byte Quat parameter, plain ret, float return in ST(0)); ECX is clobbered immediately without being read. Quat::Quat(Vector3, float) is __thiscall (this in ECX, 16-byte stack args Vector3+float cleaned by callee, returns this in EAX). GetQuatPitch is __cdecl taking const Quat*, allowing MSVC 2003 to reuse its 4-byte pushed argument slot for the float angle of the second Quat::Quat call (fstp [esp]; sub esp, 0xc). Defining GetQuatPitch earlier in the same TU (matching 0x005c13b0 < 0x005c5130) enables MSVC 2003 intra-TU escape analysis to prove &q does not alias the constructor return pointer in EAX, permitting the scheduler to interleave mov [esp+0x24], edx, mov [esp+0x2c], edx, and mov [esp+0x28], ecx immediately after the final fld of each q component before fmul [eax+...]. SROA eliminates unused Mat3 elements while preserving evaluation of m[0][0] before -m[2][0] (producing fchs; fxch st(1); fpatan).
 * 
 * Edge Cases: Non-normalized input quaternions will skew the 1 - 2*(...) matrix diagonal terms; gimbal lock near +/-90 deg pitch can reduce precision of the initial yaw extraction, though the sequential un-rotation isolates roll cleanly for standard character/camera orientations.
 */

#include "je_common.h"
#include <math.h>

struct Quat {
    float w, x, y, z;
    Quat() {}
    Quat(Vector3 axis, float angle);
    __forceinline Quat operator*(const Quat& rhs) const {
        Quat r;
        r.w = w * rhs.w - x * rhs.x - y * rhs.y - z * rhs.z;
        r.x = w * rhs.x + x * rhs.w;
        r.x = r.x + y * rhs.z - z * rhs.y;
        r.y = w * rhs.y - x * rhs.z + z * rhs.x + y * rhs.w;
        r.z = w * rhs.z + x * rhs.y - y * rhs.x + z * rhs.w;
        return r;
    }
};

struct Mat3 {
    float m[3][3];
};

extern Vector3 g_axis1;
extern Vector3 g_axis2;

__forceinline float ExtractYaw(const Quat& q) {
    float m01 = -2.0f * (q.x * q.y - q.z * q.w);
    float m11 = 1.0f - 2.0f * (q.x * q.x + q.z * q.z);
    return (float)atan2((double)m01, (double)m11);
}

float __cdecl GetQuatPitch(const Quat* q) {
    Quat tmp = *q;
    float yaw = ExtractYaw(tmp);
    tmp = Quat(g_axis1, yaw * -1.0f) * tmp;
    float m21 = 2.0f * (tmp.y * tmp.z + tmp.w * tmp.x);
    float m11 = 1.0f - 2.0f * (tmp.x * tmp.x + tmp.z * tmp.z);
    return (float)atan2((double)m21, (double)m11) * 57.29578f;
}

__forceinline void QuatToMat3(const Quat& q, Mat3& out) {
    float yz = q.y * q.y;
    yz += q.z * q.z;
    out.m[0][0] = 1.0f - 2.0f * yz;
    out.m[0][1] = 2.0f * (q.x * q.y - q.z * q.w);
    out.m[0][2] = 2.0f * (q.x * q.z + q.y * q.w);
    out.m[1][0] = 2.0f * (q.x * q.y + q.z * q.w);
    out.m[1][1] = 1.0f - 2.0f * (q.x * q.x + q.z * q.z);
    out.m[1][2] = 2.0f * (q.y * q.z - q.x * q.w);
    out.m[2][0] = 2.0f * (q.z * q.x - q.y * q.w);
    out.m[2][1] = 2.0f * (q.y * q.z + q.x * q.w);
    out.m[2][2] = 1.0f - 2.0f * (q.x * q.x + q.y * q.y);
}

float __cdecl sub_005c5130(Quat q) {
    q = Quat(g_axis1, ExtractYaw(q) * -1.0f) * q;
    float pitch = GetQuatPitch(&q);
    q = Quat(g_axis2, pitch * -0.017453292f) * q;
    Mat3 m;
    QuatToMat3(q, m);
    return (float)atan2((double)(-m.m[2][0]), (double)m.m[0][0]) * 57.29578f;
}
