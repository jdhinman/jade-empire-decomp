// Function: je_anim_004ff500
// Address:  0x004ff500 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:24:41.069Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ff500
/*
 * Notes:
 * Behavior: returns 0 if the object pointer at +0x40 is null or if the input direction length is <= 0.0001f (checked with fcomp/fnstsw on the helper result kept in ST0). Otherwise the by-value Vec3 copy (ret 0xc, three floats on the stack) is normalized in place through a thiscall Divide(float) that expects ECX=&vec and the length on the stack; it leaves a scaled reciprocal in ST0 which the original code tolerates because the following atan2 helpers and the Euler helper rebalance the x87 stack relative to their own pushes. PitchAngle computes atan2(z, sqrt(x*x+y*y)) in degrees and YawAngle computes atan2(-x, y) in degrees; MSVC evaluates the nested EulerAngles arguments right-to-left (roll 0.0f pushed first as push 0, then pitch, then yaw), storing each float result with fstp into the just-pushed pointer argument slot, which become the yaw/pitch argument slots of EulerAngles. EulerAngles(&q, yaw, pitch, 0.0f) returns &q in EAX; dereferencing it in the nested SetOrientation argument makes the compiler copy the quaternion from EAX through edi to the by-value argument area at [esp], allocate a separate 16-byte hidden return buffer for the by-value Quat result of the virtual at vtable slot 0xa0, reload the object pointer from [esi+0x40] for the thiscall, and return 1. Frame is 0x24: length float plus q plus hidden return buffer. The key idiom is that *out-param-result* (rather than a Quat local or a by-value Euler return) forces the copy-from-EAX sequence and the double reload of the object pointer.
 */

struct Vec3 {
    float x, y, z;
    Vec3* Divide(float s);
};

struct Quat {
    float x, y, z, w;
};

float VecLength(const Vec3* v);
float PitchAngle(const Vec3* v);
float YawAngle(const Vec3* v);
Quat* EulerAngles(Quat* out, float a, float b, float c);

struct AnimObj {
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
    virtual Quat SetOrientation(Quat q);
};

struct AnimSkeleton {
    char pad00[0x40];
    AnimObj* m_pObj;
    int SetFromDirection(Vec3 v);
};

int AnimSkeleton::SetFromDirection(Vec3 v) {
    if (m_pObj == 0)
        return 0;
    float len = VecLength(&v);
    if (len <= 0.0001f)
        return 0;
    v.Divide(len);
    Quat q;
    m_pObj->SetOrientation(*EulerAngles(&q, YawAngle(&v), PitchAngle(&v), 0.0f));
    return 1;
}
