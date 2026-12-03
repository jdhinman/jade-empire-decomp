// Function: je_anim_004fede0
// Address:  0x004fede0 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:40:59.728Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fede0
/*
 * Notes:
 * Animation_Skeleton.cpp polymorphic default constructor (VA 0x004FEDE0, 136 bytes, __thiscall returning this in EAX, 0 stack args, 0xC-byte local frame) for a 0x58-byte skeleton/animation instance object. Layout: +0x00 vtable pointer; +0x04..+0x13 16-byte ResRef16 constructed via je_res_00654d20; +0x14..+0x27 20-byte ResHandle sub-object containing a second ResRef16 (+0x14, calling je_res_00654d20) and a null-initialized 32-bit pointer/data word at +0x24 ([edi+0x10]); +0x28..+0x33 and +0x34..+0x3F two 3D Vec3 fields (e.g. position/offset/bounds vectors) default-zeroed during member initialization and explicitly re-assigned Vec3(0.0f, 0.0f, 0.0f) in the constructor body; +0x40 zeroed 32-bit field; +0x44 scale/weight float initialized to 1.0f (0x3F800000); +0x48 and +0x4C zeroed 32-bit fields; +0x50 zeroed boolean/byte flag; +0x54 wrapped 32-bit default-constructed member initialized from a global sentinel/default value. ABI/codegen notes: none of the sub-objects have non-trivial destructors, so /EHsc omits an SEH frame (fs:0x0). Constructing two Vec3(0,0,0) temporaries in the body reuses a single 12-byte stack slot ([esp+0x8..0x10]) whose dead stores MSVC 7.1 preserves while copy-propagating zero through EDX/ECX into the interleaved +0x28..+0x3C memberwise stores. Edge cases: constructor unconditionally initializes all fields and assumes valid non-null this in ECX.
 */

#include "je_common.h"

struct ResRef16 {
    char m_resRef[16];
    ResRef16();
};

struct ResHandle {
    ResRef16 m_resRef;
    uint32_t m_pData;
    ResHandle() : m_pData(0) {}
};

struct Vec3 {
    float x, y, z;
    Vec3() { x = 0.0f; y = 0.0f; z = 0.0f; }
    Vec3(float fx, float fy, float fz) { x = fx; y = fy; z = fz; }
};

extern uint32_t g_nDefault54;

struct Field54 {
    uint32_t val;
    Field54() : val(g_nDefault54) {}
};

struct sub_004fede0 {
    ResRef16 m_resRef;
    ResHandle m_resHandle;
    Vec3 m_vField28;
    Vec3 m_vField34;
    uint32_t m_nField40;
    float m_fField44;
    uint32_t m_nField48;
    uint32_t m_nField4c;
    uint8_t m_bField50;
    Field54 m_field54;

    virtual void vfn_00();
    sub_004fede0();
};

sub_004fede0::sub_004fede0() {
    m_nField40 = 0;
    m_bField50 = 0;
    m_vField28 = Vec3(0.0f, 0.0f, 0.0f);
    m_vField34 = Vec3(0.0f, 0.0f, 0.0f);
    m_nField48 = 0;
    m_nField4c = 0;
    m_fField44 = 1.0f;
}
