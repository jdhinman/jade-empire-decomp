// Function: je_anim_004053a0
// Address:  0x004053a0 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:28:15.112Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004053a0
/*
 * Notes:
 * 14-byte __thiscall constructor of a small POD-like struct in Animation_Skeleton.cpp. It zeroes three consecutive int members at offsets +0x8, +0xC and +0x10 and leaves the two dwords at +0x0/+0x4 untouched, so those are probably a base subobject or members initialized elsewhere. No calls, no branches, no stack frame; the object is returned in EAX as the C++ ABI requires. The key codegen fact for modding: only a this-returning function (constructor or a method returning this) reproduces the target's register split mov eax,ecx / xor ecx,ecx; a plain void method always keeps this in ECX and zeros EAX instead, no matter how the fields are spelled.
 */

struct AnimResetTarget {
    int m_unknown0;
    int m_unknown4;
    int m_field8;
    int m_fieldC;
    int m_field10;

    AnimResetTarget();
};

AnimResetTarget::AnimResetTarget() {
    m_field8 = 0;
    m_fieldC = 0;
    m_field10 = 0;
}
