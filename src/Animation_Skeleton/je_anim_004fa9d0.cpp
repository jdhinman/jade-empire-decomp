// Function: je_anim_004fa9d0
// Address:  0x004fa9d0 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:14:25.854Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fa9d0
/*
 * Notes:
 * Animation_Skeleton.cpp derived class constructor (VA 0x004FA9D0, 193 bytes, 45 instructions, __thiscall taking only this in ECX and returning this in EAX). Sets up standard MSVC 2003 /EHsc SEH frame unwinding across three EH states: state 0 after constructing the 0x40-byte polymorphic base (je_game_004d8030) and installing the derived vtable at +0x00; state 1 after constructing the 0x120-byte member at +0x40 (je_crt_004d8fa0); the 0x28-byte member at +0x160 (je_game_004e26c0) has a trivial destructor and does not advance the EH state; a 3-float vector at +0x188..+0x193 is initialized component-wise from global default coordinates before constructing the 0x20-byte member at +0x198 (je_anim_004fe180), which advances the EH state to 2. The constructor body calls the base initialization helper (je_game_004d8120), zeroes 32-bit fields at +0x194 and +0x1B8, and invokes an inlined base helper that queries virtual slot +0x7C (vtable index 31): if the returned pointer is non-null, it queries slot +0x7C again and sets its +0x04 flag field to 2. Using a base-class inline helper preserves virtual dispatch through [this]+0x7C rather than MSVC constructor devirtualization, while per-component vector initialization avoids an extra lea base pointer and matches exact instruction scheduling and register allocation. Edge case: if virtual slot +0x7C returns NULL, the flag write at [eax+0x4] is skipped cleanly.
 */

#include "je_common.h"

struct SubInfo {
    uint32_t m_nField00;
    uint32_t m_nFlags;
};

extern Vector3 g_vDefaultVec;

struct DefaultVec3 {
    float x;
    float y;
    float z;
    DefaultVec3() : x(g_vDefaultVec.x), y(g_vDefaultVec.y), z(g_vDefaultVec.z) {}
};

struct BaseAnimObject {
    BaseAnimObject();
    virtual ~BaseAnimObject();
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
    virtual SubInfo *GetSubInfo();

    void InitBase();

    void SetDefaultSubInfoFlags() {
        if (GetSubInfo() != 0) {
            GetSubInfo()->m_nFlags = 2;
        }
    }

    uint8_t m_aBaseData[0x3c];
};

struct SkeletonMember40 {
    SkeletonMember40();
    ~SkeletonMember40();
    uint8_t m_aData[0x120];
};

struct SkeletonMember160 {
    SkeletonMember160();
    uint8_t m_aData[0x28];
};

struct SkeletonMember198 {
    SkeletonMember198();
    ~SkeletonMember198();
    uint8_t m_aData[0x20];
};

class sub_004fa9d0 : public BaseAnimObject {
public:
    sub_004fa9d0();
    virtual ~sub_004fa9d0();

    SkeletonMember40 m_Member40;
    SkeletonMember160 m_Member160;
    DefaultVec3 m_vDefault;
    uint32_t m_nField194;
    SkeletonMember198 m_Member198;
    uint32_t m_nField1B8;
};

sub_004fa9d0::sub_004fa9d0()
    : BaseAnimObject()
    , m_Member40()
    , m_Member160()
    , m_vDefault()
    , m_Member198()
{
    InitBase();
    m_nField194 = 0;
    m_nField1B8 = 0;
    SetDefaultSubInfoFlags();
}
